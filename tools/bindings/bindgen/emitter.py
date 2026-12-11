"""C++ emitter in the house style (OgreBindingsPlan.md section 6.4).

``plan_class`` turns one model class into a ``ClassPlan`` of member decisions;
``render_header``/``render_cpp`` write the two files. ``emit_library`` and
``check_library`` drive the whole library including Register.cpp, the enum file
and the project items (register.py, project.py).

Emitted C++ stays inside the MSVC2010 subset: no auto, range-for, enum class,
constexpr, defaulted or deleted functions, alias templates; ``nullptr`` and
``static_assert`` are allowed.
"""

import collections
import pathlib
import re

from . import PROJECT_ROOT, MODELS_DIR, BindgenError
from .typemap import (TypeRef, Environment, discover_known_bindings, cpp03, value_spelling,
                      OPERATOR_LUA_NAMES, UNARY_LUA_NAMES, METAMETHOD_ALIASES, REDUNDANT_OPERATORS)


class EmitError(BindgenError):
    pass


# Names a before_call or after_call statement uses for the generated body's own locals; an
# argument the header gives one of these names is reached by its generated name instead.
STATEMENT_LOCALS = {"L", "self", "result", "argc", "error"}
STRING_LITERAL = re.compile(r'"(?:\\.|[^"\\])*"')

RESERVED_NAMES = {"L", "self", "argc", "result", "error", "idx", "ud", "int", "float", "double", "char", "bool",
                  "short", "long", "unsigned", "signed", "void", "class", "struct", "new", "delete", "this",
                  "default", "template", "typename", "operator", "register", "static", "const", "return",
                  "union", "enum", "namespace", "using", "true", "false", "nullptr", "NULL"}

SKIP_REASONS = [
    "operator", "ambiguous overload: ", "manual dispatch in ", "manual binding (published contract) in ",
    "unsupported return type (", "unsupported arg type (", "out parameter (", "pointer not confirmed as one value (", "not exported from ", "no RVA",
    "default argument needs unexported symbol ", "macro-generated member (", "internal API (underscore prefix)",
    "deprecated", "template method", "variadic", "event (manual on/off)", "re-enters render loop",
    "owned by the game's startup and shutdown", "requires a C++ listener implementation",
    "raw pointer argument or return", "Ogre iterator type", "returns unbound ", "not in allow list",
    "constructor on an engine-owned type", "protected or private", "unsupported type",
    "changes an integer value in place",
]

SECTION_GETTERS = "// Getters and setters"
SECTION_METHODS = "// Methods"
SECTION_STATICS = "// Statics and constructors"
SECTION_REGISTRATION = "// Registration"

# Out-argument strategies (plan 4.7) dispatch like the type they read.
DISPATCH_STRATEGY = {"fill_table": "table", "fill_value": "value", "fill_shared_ptr": "shared_ptr",
                     "in_ptr_value": "value"}
NULL_DEFAULTS = ("0", "NULL", "nullptr", "((void*)0)")

# C++ assignment operators change the object and return *this.
ASSIGNMENT_OPERATORS = ("=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=")

BANNER_MANAGED = "// GENERATED FILE - do not edit. Regenerate with: {command}"
BANNER_SCAFFOLD = "// GENERATED SCAFFOLD. Regenerate with: {command}"


# ---------------------------------------------------------------------------
# Plan structures


class ParamPlan:
    def __init__(self, ref, name, default, default_symbols, strategy, nullable=False, out=False, header_name=None):
        self.ref = ref
        self.name = name
        # The name the SDK header gives the argument; name differs when it is a C++ keyword or a
        # name the generated body uses itself (idx becomes idx_).
        self.header_name = header_name or name
        self.default = default
        self.default_symbols = default_symbols or []
        self.strategy = strategy
        self.nullable = nullable
        self.out = out

    @property
    def optional(self):
        return self.default is not None


class Member:
    def __init__(self, record, kind, owner, declared_in):
        self.record = record
        self.kind = kind            # method | static | ctor
        self.owner = owner
        self.declared_in = declared_in
        self.name = record["name"]
        self.lua_name = self.name
        self.status = "bound"
        self.reason = ""
        self.ret = None
        self.params = []
        self.arities = []
        self.dropped = []           # (arity, reason)
        self.params_end = None      # C++ arguments Lua can pass, when a defaulted one ends the call
        self.returned = []          # trailing number slots returned after the result (out_scalars)
        self.metamethod = None      # __add ...
        self.helper = None          # static helper name when dispatched
        self.index_in_group = 0

    @property
    def flattened(self):
        # A template instance's own members are declared in the template, not inherited.
        return self.declared_in not in (self.owner, self.owner.split("<", 1)[0])

    @property
    def is_const(self):
        return bool(self.record.get("const"))

    @property
    def line(self):
        return self.record.get("line", 0)

    @property
    def header(self):
        return self.record.get("header", "")

    @property
    def link_status(self):
        return self.record.get("link", {}).get("status", "unknown")

    def skip(self, reason):
        self.status = "skipped"
        self.reason = reason
        return self

    def signature(self):
        """Provenance signature: Qualified::name(params) [const] -> ret."""
        params = []
        for param in self.record.get("params", []):
            text = "%s %s" % (param.get("type", "?"), param.get("name", ""))
            if param.get("default") is not None:
                text += " = " + param["default"]
            params.append(text.strip())
        const = " const" if self.record.get("const") else ""
        ret = self.record.get("return", {}).get("type", "void")
        return "%s::%s(%s)%s -> %s" % (self.declared_in, self.name, ", ".join(params), const, ret)

    def provenance(self):
        args = ", args %d" % self.params_end if self.params_end is not None else ""
        return "// %s  [%s:%d, %s%s]" % (self.signature(), self.header, self.line, self.link_status, args)

    def skip_line(self):
        ret = self.record.get("return", {}).get("type", "void")
        name = self.lua_name if self.record.get("operator") else self.name
        # Constructor templates are recorded as "SharedPtr<T>"; the skip grammar takes a plain name.
        name = name.split("<", 1)[0]
        return "  line %d: %s %s(...) - %s" % (self.line, ret, name, self.reason)

    def lua_signature(self, arity=None):
        parts = []
        for index, param in enumerate(self.params):
            text = "%s %s" % (param.ref.lua_name(), param.name)
            if arity is not None and index >= arity:
                break
            if param.optional and arity is None:
                text = "[" + text + "]"
            parts.append(text)
        return "%s(%s)" % (self.lua_name, ", ".join(parts))


class FieldPlan:
    def __init__(self, record, owner, declared_in, ref):
        self.record = record
        self.owner = owner
        self.declared_in = declared_in
        self.name = record["name"]
        self.ref = ref
        self.getter = False
        self.setter = False
        self.reason = ""
        self.constant = bool(record.get("static"))

    @property
    def line(self):
        return self.record.get("line", 0)

    def skip_line(self):
        return "  line %d: %s (%s) - %s" % (self.line, self.name, self.record.get("type", "?"), self.reason)


class Group:
    def __init__(self, lua_name, kind):
        self.lua_name = lua_name
        self.cpp_name = lua_name    # C++ identifier of the dispatcher; differs only to avoid a C++ clash
        self.kind = kind            # method | static | ctor
        self.members = []
        self.ambiguous = ""
        self.manual = False

    @property
    def multi(self):
        """True for a real overload group; a single method with defaults keeps its arity ladder inline."""
        return len(self.members) > 1


class ClassPlan:
    def __init__(self, env, qualified, record, rule, kind, lua_name, metatable, wrapped=None, element=None, binding=None):
        self.env = env
        self.qualified = qualified
        self.record = record
        self.rule = rule
        self.kind = kind            # table | value | borrowed | shared_ptr
        self.lua_name = lua_name
        self.binding = binding or lua_name + "Binding"
        self.metatable = metatable
        self.wrapped = wrapped or qualified      # C++ type stored in the userdata
        self.element = element                  # SharedPtr element
        self.groups = collections.OrderedDict()
        self.static_groups = collections.OrderedDict()
        self.ctor_group = None
        self.fields = []
        self.constants = []
        self.skipped_members = []
        self.skipped_fields = []
        self.parent = None
        self.includes = set()
        self.manual = False
        self.has_operator_index = False
        self.needs_has_field = False
        self.lightuserdata = []
        self.fast_arrays = []
        self.notes = []
        self.reversed = {}          # operator_mul -> [(lhs ParamPlan, return TypeRef, free record)]

    @property
    def header(self):
        return self.record.get("header", "")

    @property
    def lua_type(self):
        return self.metatable[len("KenshiLua."):]

    @property
    def file_stem(self):
        return self.binding

    @property
    def is_table(self):
        return self.kind == "table"

    @property
    def is_enum_struct(self):
        return self.kind == "enum_struct"

    @property
    def local_receiver(self):
        """The receiver is a stack temporary read from Lua, not a pointer to the wrapped object."""
        return self.kind in ("table", "enum_struct")

    @property
    def owned(self):
        return self.kind in ("value", "shared_ptr")

    def all_groups(self):
        for group in self.groups.values():
            yield group
        for group in self.static_groups.values():
            yield group
        if self.ctor_group:
            yield self.ctor_group

    def bound_members(self):
        for group in self.all_groups():
            for member in group.members:
                yield member


# ---------------------------------------------------------------------------
# Planning


def default_rule(qualified):
    from .config import ClassRule
    return ClassRule({"name": qualified}, "<default>")


def sanitize(name, used):
    name = name or "arg"
    if name in RESERVED_NAMES or not re.match(r"^[A-Za-z_]\w*$", name):
        name = name.strip("_") + "_"
        if not re.match(r"^[A-Za-z_]", name):
            name = "arg_" + name
    base = name
    counter = 2
    while name in used:
        name = "%s%d" % (base, counter)
        counter += 1
    used.add(name)
    return name


def operator_lua_name(name, param_count, is_static):
    symbol = name[len("operator"):].strip()
    operands = param_count + (0 if is_static else 1)
    if symbol in ("-", "+") and operands == 1:
        return "operator_" + UNARY_LUA_NAMES[symbol]
    if symbol in OPERATOR_LUA_NAMES:
        return "operator_" + OPERATOR_LUA_NAMES[symbol]
    cleaned = re.sub(r"[^A-Za-z0-9_]+", "_", symbol).strip("_")
    return "operator_" + (cleaned or "unknown")


class Planner:
    def __init__(self, env):
        self.env = env
        self.config = env.config
        self.model = env.model

    # Class kinds

    def class_kind(self, qualified):
        if qualified in self.config.enum_structs:
            return "enum_struct"
        if qualified in self.config.tables:
            return "table"
        if qualified in self.config.values:
            return "value"
        return "borrowed"

    def plan_class(self, qualified):
        record = self.model["classes"].get(qualified)
        template, substitutions = qualified, None
        if record is None and "<" in qualified:
            # A configured template instance (MyGUI::types::TPoint<int>) is the template's
            # record with its parameters replaced by the instance's arguments.
            template = qualified.split("<", 1)[0]
            record = self.model["classes"].get(template)
            params = (record or {}).get("template_params") or []
            args = template_arguments(qualified)
            if record is not None and len(params) != len(args):
                raise EmitError("template instance %s gives %d argument(s); %s takes %d"
                                % (qualified, len(args), template, len(params)))
            substitutions = dict(zip(params, args))
        if record is None:
            raise EmitError("class %s is not in the model" % qualified)
        rule = self.config.class_rules.get(qualified) or default_rule(qualified)
        kind = self.class_kind(qualified)
        lua_name = self.config.class_lua_name(qualified)
        plan = ClassPlan(self.env, qualified, record, rule, kind, lua_name, self.config.metatable(lua_name),
                         wrapped=cpp03(qualified), binding=self.config.binding_name(qualified))
        self.populate(plan, record, template, substitutions=substitutions)
        return plan

    def plan_shared_ptr(self, typedef_name):
        spec = self.config.shared_ptr[typedef_name]
        template = self.env.shared_ptr_template
        record = self.model["classes"].get(template)
        if record is None:
            raise EmitError("SharedPtr template %s is not in the model" % template)
        rule = self.config.class_rules.get(template) or default_rule(template)
        element = spec["element"]
        wrapped = "%s<%s>" % (template, element)
        plan = ClassPlan(self.env, typedef_name, record, rule, "shared_ptr", spec["lua"],
                         self.config.metatable(spec["lua"]), wrapped=cpp03(wrapped), element=element)
        params = record.get("template_params") or ["T"]
        substitutions = {params[0]: element}
        self.populate(plan, record, template, substitutions=substitutions)
        return plan

    # Population

    def populate(self, plan, record, qualified, substitutions):
        members = []
        fields = []
        owner = plan.qualified if plan.kind != "shared_ptr" else qualified
        self.collect_members(plan, record, owner, qualified, members, fields, substitutions, first=True, seen=set())
        if plan.kind in ("table", "value"):
            self.add_implicit_copy_constructor(plan, record, plan.qualified, members)
        for member in members:
            self.decide_member(plan, member, substitutions)
        self.add_reversed_operators(plan, members)
        for field in fields:
            self.decide_field(plan, field)
        self.build_groups(plan, members)
        self.finish_includes(plan)
        companion = plan.env.config.source_dir / (plan.binding + ".manual.cpp")
        plan.manual = companion.is_file()

    def collect_members(self, plan, record, owner, declared_in, members, fields, substitutions, first, seen):
        """Own public members plus flattened members of unbound or non-first bases."""
        if declared_in in seen:
            return
        seen.add(declared_in)
        for method in record.get("methods", []):
            if method.get("dtor") or (method.get("ctor") and plan.kind == "enum_struct"):
                continue
            kind = "ctor" if method.get("ctor") else ("static" if method.get("static") else "method")
            member = Member(method, kind, owner, declared_in)
            params = record.get("template_params") or []
            if substitutions:
                member.record = substitute(method, substitutions, declared_in, params)
            members.append(member)
        for field in record.get("fields", []):
            params = record.get("template_params") or []
            ref = TypeRef(substitute(field, substitutions, declared_in, params) if substitutions else field,
                          self.env, owner)
            fields.append(FieldPlan(field, owner, declared_in, ref))
        if plan.kind == "shared_ptr":
            return
        for index, base in enumerate(record.get("bases", [])):
            name = base.get("name", "")
            if not name or self.config.is_ignored_base(name):
                continue
            is_first = first and index == first_real_base_index(record, self.config)
            if is_first and self.env.is_bound(name):
                plan.parent = name
                continue
            base_record = self.model["classes"].get(name)
            if base_record is None:
                plan.notes.append("base %s of %s is not in the model; its members are not flattened" % (name, owner))
                continue
            if self.env.is_bound(name) and not is_first:
                # A bound non-first base cannot be the metatable parent; flatten its public members.
                pass
            # A templated base (MyGUI::Singleton<ClipboardManager>) contributes its members with its
            # template parameters replaced by the arguments this class gives it.
            base_substitutions = substitutions
            params = base_record.get("template_params") or []
            args = template_arguments(base.get("type", ""))
            if params and len(args) == len(params):
                base_substitutions = dict(substitutions or {})
                for param, arg in zip(params, args):
                    base_substitutions[param] = self.qualify_template_argument(arg, owner)
            self.collect_members(plan, base_record, owner, name, members, fields, base_substitutions, first=False, seen=seen)

    def qualify_template_argument(self, argument, owner):
        argument = argument.strip()
        if owner == argument or owner.endswith("::" + argument):
            return owner
        namespace = self.config.namespace
        if namespace and (namespace + "::" + argument) in self.model["classes"]:
            return namespace + "::" + argument
        return argument

    def add_implicit_copy_constructor(self, plan, record, qualified, members):
        """Value and table types construct from their own Lua form through the implicit copy constructor."""
        for member in members:
            if member.kind == "ctor" and len(member.record.get("params", [])) == 1:
                param = member.record["params"][0]
                if param.get("base") == qualified and not param.get("pointer"):
                    return
        synthetic = {
            "name": record["name"], "ctor": True, "inline": True, "access": "public",
            "params": [{"type": "const %s &" % qualified, "canonical": "const %s &" % qualified, "base": qualified,
                        "base_kind": record.get("kind", "class"), "reference": "lvalue", "const": True, "name": "other"}],
            "return": {"type": "void", "canonical": "void"}, "line": record.get("line", 0),
            "header": record.get("header", ""), "link": {"status": "inline", "evidence": {"source": "implicit copy constructor"}},
        }
        members.append(Member(synthetic, "ctor", qualified, qualified))

    def add_reversed_operators(self, plan, members):
        """Free operators with the class as the right operand (Real * Vector3) for __mul and friends."""
        if plan.kind not in ("table", "value"):
            return
        plan.reversed = {}
        for free in self.model.get("free_functions", []):
            params = free.get("params", [])
            if len(params) != 2 or free.get("link", {}).get("status") not in ("inline", "exported"):
                continue
            if params[1].get("base") != plan.qualified or params[1].get("pointer"):
                continue
            symbol = free["name"][len("operator"):].strip()
            lua = OPERATOR_LUA_NAMES.get(symbol)
            if lua not in METAMETHOD_ALIASES or lua in ("eq", "lt", "le"):
                continue
            lhs = TypeRef(params[0], self.env, plan.qualified)
            strategy, reason, _, _ = self.param_strategy(lhs, params[0], plan)
            if reason or strategy not in ("integer", "number", "table", "value", "value_read"):
                continue
            ret = TypeRef(free.get("return", {}), self.env, plan.qualified)
            if self.return_reason(ret, plan):
                continue
            plan.reversed.setdefault("operator_" + lua, []).append((ParamPlan(lhs, "lhs", None, [], strategy), ret, free))

    # Member decisions

    def inherited_deny(self, plan, name, lua_name):
        """Deny reasons declared on a bound base apply to re-declarations in derived classes."""
        pending = [plan.qualified]
        seen = set()
        while pending:
            current = pending.pop()
            if current in seen:
                continue
            seen.add(current)
            rule = self.config.class_rules.get(current)
            if rule is not None and current != plan.qualified:
                reason = rule.deny_reason(name) or rule.deny_reason(lua_name)
                if reason:
                    return reason
            record = self.model["classes"].get(current)
            for base in (record or {}).get("bases", []):
                pending.append(base.get("name", ""))
        return None

    def decide_member(self, plan, member, substitutions):
        record = member.record
        config = self.config
        rule = plan.rule
        name = member.name
        if record.get("access", "public") != "public":
            return member.skip("protected or private")
        is_operator = bool(record.get("operator"))
        param_count = len(record.get("params", []))
        if is_operator and not record.get("conversion"):
            member.lua_name = operator_lua_name(name, param_count, member.kind == "static")
        elif record.get("conversion"):
            target = TypeRef(record.get("return", {}), self.env, plan.qualified)
            member.lua_name = "operator_" + re.sub(r"\W+", "_", target.bare).strip("_")
        if member.kind == "ctor":
            member.lua_name = plan.lua_name
        # Deny lists first: they carry the authoritative reasons.
        deny = rule.deny_reason(name) or (rule.deny_reason(member.lua_name) if is_operator else None)
        if not deny and member.kind != "ctor":
            deny = self.inherited_deny(plan, name, member.lua_name)
        if deny:
            return member.skip(deny)
        if config.is_denied_by_pattern(name):
            return member.skip("internal API (underscore prefix)")
        if member.kind == "ctor":
            if plan.kind == "borrowed":
                return member.skip("constructor on an engine-owned type")
            if config.constructors == "none":
                return member.skip("constructor on an engine-owned type")
        elif not rule.is_allowed(name) and not (plan.qualified in config.singletons and name in ("getSingleton", "getSingletonPtr")):
            return member.skip("not in allow list")
        if record.get("template"):
            return member.skip("template method")
        if record.get("variadic"):
            return member.skip("variadic")
        if record.get("deprecated"):
            return member.skip("deprecated")
        if record.get("macro") and record["macro"] not in config.bind_macros:
            return member.skip("macro-generated member (%s)" % record["macro"])
        if is_operator:
            lua = member.lua_name[len("operator_"):]
            # An enum struct is an integer in Lua: its own == and <, and bit.bor, cover these.
            if plan.kind in ("borrowed", "enum_struct"):
                return member.skip("operator")
            if lua in REDUNDANT_OPERATORS or record.get("conversion") and False:
                return member.skip("operator")
            if lua == "index":
                if plan.kind != "table":
                    return member.skip("operator")
            member.metamethod = METAMETHOD_ALIASES.get(lua)
        elif plan.kind == "enum_struct" and member.kind == "method" and not record.get("const"):
            return member.skip("changes an integer value in place")
        # Link
        status = member.link_status
        if status == "missing":
            return member.skip("no RVA" if config.link_fallback == "rva_comment" else "not exported from %s" % config.library_name)
        if status == "unknown" and not record.get("inline"):
            return member.skip("not exported from %s" % (config.library_name or "the library"))
        # Return type
        if member.kind != "ctor":
            member.ret = TypeRef(record.get("return", {}), self.env, plan.qualified)
            reason = self.return_reason(member.ret, plan)
            if reason:
                return member.skip(reason)
        else:
            member.ret = TypeRef({"type": "void", "canonical": "void"}, self.env, plan.qualified)
        # Parameters
        used = set()
        raw_params = record.get("params", [])
        dropped_from = None
        for index, raw in enumerate(raw_params):
            ref = TypeRef(raw, self.env, plan.qualified)
            pname = sanitize(raw.get("name", ""), used)
            default = raw.get("default")
            strategy, reason, nullable, out = self.param_strategy(ref, raw, plan, member)
            if reason:
                # A defaulted argument Lua cannot pass ends the Lua call there, as a C++ call
                # may stop before it (ListBox::addItem(name), Any data = Any::Null).
                if default is not None and all(p.get("default") is not None for p in raw_params[index:]):
                    for later in raw_params[index:]:
                        for symbol in later.get("default_symbols") or []:
                            if symbol.get("link") not in ("exported", "inline", "rva"):
                                return member.skip("default argument needs unexported symbol %s" % symbol.get("name", "?"))
                    dropped_from = (index, reason)
                    member.params_end = index
                    break
                return member.skip(reason)
            member.params.append(ParamPlan(ref, pname, default, raw.get("default_symbols"), strategy, nullable, out,
                                           raw.get("name") or pname))
        # Number slots Lua receives as extra results must trail every argument Lua passes, and
        # those arguments must all be required, so the C++ call always has every argument.
        returned = [p for p in member.params if p.out]
        if returned:
            first = member.params.index(returned[0])
            label = "%s %s" % (returned[0].ref.spelling, returned[0].name)
            if not all(p.out for p in member.params[first:]):
                return member.skip("out parameter (%s) before other arguments" % label)
            if any(p.optional for p in member.params[:first]):
                return member.skip("out parameter (%s) after optional arguments" % label)
            member.params = member.params[:first]
            member.returned = returned
        # operator[] on table types: scalar result required
        if is_operator and member.lua_name == "operator_index":
            if member.ret.category not in ("number", "integer") or member.is_const is False:
                return member.skip("operator")
            plan.has_operator_index = True
        # Arities from defaults, dropping those whose default needs an unexported symbol
        total = len(member.params)
        first_default = total
        for index, param in enumerate(member.params):
            if param.optional:
                first_default = index
                break
        arities = []
        for arity in range(first_default, total + 1):
            missing = []
            for param in member.params[arity:]:
                for symbol in param.default_symbols:
                    if symbol.get("link") not in ("exported", "inline", "rva"):
                        missing.append(symbol.get("name", "?"))
            if missing and arity < total:
                member.dropped.append((arity, "default argument needs unexported symbol %s" % missing[0]))
                continue
            arities.append(arity)
        member.arities = arities
        if dropped_from is not None:
            member.dropped.append(dropped_from)
        return member

    def return_reason(self, ref, plan):
        cat = ref.category
        if cat == "void":
            return ""
        if ref.is_iterator():
            return "Ogre iterator type"
        if ref.is_raw_scalar_pointer() or (ref.pointer > 1):
            return "raw pointer argument or return"
        if cat in ("bool", "integer", "number", "enum", "string", "table", "value", "shared_ptr", "special"):
            if ref.pointer and cat not in ("string",):
                return "raw pointer argument or return"
            return ""
        if cat == "bound":
            if not ref.is_indirect:
                return "unsupported return type (%s)" % ref.bare
            return ""
        if cat == "pair":
            if all(element.category in ("bool", "integer", "number", "enum") for element in ref.pair_elements()):
                return ""
            return "unsupported return type (%s)" % ref.bare
        if cat == "array":
            return ""
        if cat == "library_unbound":
            return "returns unbound %s type %s (tier 3)" % (self.config.name, ref.bare)
        if cat == "lightuserdata":
            return ""
        return "unsupported return type (%s)" % ref.bare

    def param_strategy(self, ref, raw, plan, member=None):
        """Return (strategy, skip_reason, nullable, out)."""
        cat = ref.category
        default = raw.get("default")
        if ref.is_iterator():
            return "", "Ogre iterator type", False, False
        if ref.pointer > 1 or (ref.array and cat not in ("string",)):
            return "", "raw pointer argument or return", False, False
        if cat in ("bool", "integer", "number", "enum"):
            if ref.pointer or (ref.reference and not ref.const):
                return self.out_param(ref, raw, cat, member)
            return cat, "", False, False
        if cat == "string":
            if ref.reference and not ref.const and ref.pointer == 0:
                return self.out_param(ref, raw, cat, member)
            return "string", "", False, False
        if cat == "table":
            if ref.pointer or (ref.reference and not ref.const):
                return self.out_param(ref, raw, cat, member)
            return "table", "", False, False
        if cat == "value":
            if ref.pointer or (ref.reference and not ref.const):
                return self.out_param(ref, raw, cat, member)
            spec = self.converting_sources(ref.detail)
            return ("value_read" if spec else "value"), "", False, False
        if cat == "shared_ptr":
            if ref.pointer or (ref.reference and not ref.const):
                return self.out_param(ref, raw, cat, member)
            return "shared_ptr", "", False, False
        if cat == "special":
            if ref.pointer or (ref.reference and not ref.const):
                return self.out_param(ref, raw, cat, member)
            return "special", "", False, False
        if cat == "bound":
            if ref.pointer == 1:
                nullable = default is not None and default.strip() in ("0", "NULL", "nullptr", "((void*)0)")
                return "bound", "", nullable, False
            if ref.reference:
                return "bound_ref", "", False, False
            return "", "unsupported arg type (%s)" % ref.bare, False, False
        if cat == "library_unbound":
            return "", "returns unbound %s type %s (tier 3)" % (self.config.name, ref.bare), False, False
        if cat == "array":
            key = "%s::%s" % (member.declared_in, member.name) if member is not None else ""
            if ref.reference and not ref.const and key not in self.config.read_only_references:
                return "", "out parameter (%s %s)" % (raw.get("type", "?"), raw.get("name", "")), False, False
            return "array", "", False, False
        if ref.is_raw_scalar_pointer() or ref.array:
            return "", "raw pointer argument or return", False, False
        return "", "unsupported arg type (%s)" % ref.bare, False, False

    def out_param(self, ref, raw, cat, member=None):
        """A non-const reference, or a pointer, to a scalar, table, value or shared pointer (plan 4.7).

        With out_params = "fill" the caller passes the object and the call fills it, as in C++.
        Lua cannot change a number in place, so a number, boolean or enum slot is either skipped
        or, with out_scalars = "return", left out of the Lua arguments and returned after the
        result. A pointer can hold an array, so a pointer argument binds only when its member is
        listed in single_value_pointers.
        """
        config = self.config
        label = "%s %s" % (raw.get("type", "?"), raw.get("name", ""))
        if ref.pointer:
            if ref.is_raw_scalar_pointer() and ref.const:
                return "", "raw pointer argument or return", False, False
            key = "%s::%s" % (member.declared_in, member.name) if member is not None else ""
            if key not in config.single_value_pointers:
                return "", "pointer not confirmed as one value (%s)" % label, False, False
        if config.out_params != "fill":
            return "", "out parameter (%s)" % label, False, False
        if ref.pointer and ref.const:
            if cat == "value":
                default = raw.get("default")
                return "in_ptr_value", "", default is not None and default.strip() in NULL_DEFAULTS, False
            return "", "unsupported arg type (%s)" % ref.bare, False, False
        if cat in ("bool", "integer", "number", "enum"):
            if config.out_scalars != "return":
                return "", "out parameter (%s)" % label, False, False
            return "ret_" + cat, "", False, True
        if cat == "table" and config.tables[ref.detail].get("store"):
            return "fill_table", "", False, False
        if cat in ("value", "shared_ptr"):
            return "fill_" + cat, "", False, False
        return "", "out parameter (%s)" % label, False, False

    def converting_sources(self, value_type):
        """Lua-readable types a value type is implicitly constructible from (plan 4.2)."""
        record = self.model["classes"].get(value_type)
        if not record:
            return []
        sources = []
        for method in record.get("methods", []):
            if not method.get("ctor") or method.get("explicit") or method.get("access", "public") != "public":
                continue
            params = method.get("params", [])
            if len(params) != 1 or method.get("template"):
                continue
            ref = TypeRef(params[0], self.env, value_type)
            if ref.category in ("value", "table") and ref.detail != value_type and not ref.pointer:
                sources.append(("userdata" if ref.category == "value" else "table", ref))
            elif ref.category == "string":
                sources.append(("string", ref))
            elif ref.category in ("integer", "number"):
                sources.append((ref.category, ref))
        # const char* and std::string constructors are one Lua source; so are two integer widths.
        unique = []
        seen = set()
        for kind, ref in sources:
            key = (kind, ref.detail if kind in ("userdata", "table") else "")
            if key in seen:
                continue
            seen.add(key)
            unique.append((kind, ref))
        return unique

    def decide_field(self, plan, field):
        record = field.record
        config = self.config
        ref = field.ref
        if record.get("access", "public") != "public":
            field.reason = "protected or private"
            return plan.skipped_fields.append(field) if False else None
        deny = plan.rule.deny_reason(field.name)
        if deny:
            field.reason = deny
            return plan.skipped_fields.append(field)
        if config.is_denied_by_pattern(field.name):
            field.reason = "internal API (underscore prefix)"
            return plan.skipped_fields.append(field)
        if not plan.rule.is_allowed(field.name):
            field.reason = "not in allow list"
            return plan.skipped_fields.append(field)
        if record.get("macro"):
            field.reason = "macro-generated member (%s)" % record["macro"]
            return plan.skipped_fields.append(field)
        if "delegates::" in ref.canonical or "delegates::" in ref.spelling:
            field.reason = "event (manual on/off)"
            return plan.skipped_fields.append(field)
        if field.constant:
            status = record.get("link", {}).get("status", "unknown")
            if status == "missing":
                field.reason = "no RVA" if config.link_fallback == "rva_comment" else "not exported from %s" % config.library_name
                return plan.skipped_fields.append(field)
            if ref.category in ("bool", "integer", "number", "enum", "string", "table", "value") and not ref.pointer:
                plan.constants.append(field)
                return None
            field.reason = "unsupported type"
            return plan.skipped_fields.append(field)
        if ref.array:
            field.reason = "unsupported type"
            return plan.skipped_fields.append(field)
        fast_array = re.match(r"^Ogre::FastArray<(.+)>$", fast_array_spelling(ref.spelling))
        if fast_array and config.mode == "scaffold":
            field.getter = True
            field.setter = True
            plan.fast_arrays.append((field, fast_array.group(1).strip()))
            plan.fields.append(field)
            return None
        cat = ref.category
        if cat in ("bool", "integer", "number", "enum", "string", "table", "value", "shared_ptr", "special") and not ref.pointer:
            field.getter = True
            field.setter = cat not in ("string",) or True
            plan.fields.append(field)
            return None
        if cat == "bound" and ref.pointer == 1:
            field.getter = True
            field.setter = True
            plan.fields.append(field)
            return None
        if cat == "lightuserdata":
            field.getter = True
            field.setter = False
            plan.fields.append(field)
            plan.lightuserdata.append("  - %s_get_%s: %s (unbound pointer)" % (plan.lua_name, field.name, cpp03(ref.spelling)))
            return None
        if cat == "library_unbound":
            field.reason = "returns unbound %s type %s (tier 3)" % (config.name, ref.bare)
        else:
            field.reason = "unsupported type"
        plan.skipped_fields.append(field)
        return None

    # Grouping and dispatch feasibility

    def build_groups(self, plan, members):
        for member in members:
            if member.status == "skipped":
                if member.kind == "ctor" and plan.kind == "borrowed":
                    continue
                if member.reason == "protected or private":
                    continue
                plan.skipped_members.append(member)
                continue
            if member.kind == "ctor":
                if plan.ctor_group is None:
                    plan.ctor_group = Group(plan.lua_name, "ctor")
                plan.ctor_group.members.append(member)
            elif member.kind == "static":
                plan.static_groups.setdefault(member.lua_name, Group(member.lua_name, "static")).members.append(member)
            else:
                plan.groups.setdefault(member.lua_name, Group(member.lua_name, "method")).members.append(member)
        # A static sharing a name with an instance method keeps its Lua name (statics live on the
        # class table, instance methods on the metatable); only the C++ dispatcher needs a distinct
        # identifier inside the binding class.
        for lua_name, group in plan.static_groups.items():
            # getInstance is also the managed binding's receiver accessor (getInstance(L, idx)).
            if lua_name in plan.groups or lua_name == "getInstance":
                group.cpp_name = "static_" + lua_name
        for lua_name, group in plan.groups.items():
            if lua_name == "getInstance":
                group.cpp_name = "method_" + lua_name
        for group in list(plan.all_groups()):
            self.check_group(plan, group)
        plan.groups = collections.OrderedDict((k, g) for k, g in plan.groups.items() if g.members)
        plan.static_groups = collections.OrderedDict((k, g) for k, g in plan.static_groups.items() if g.members)
        if plan.ctor_group and not plan.ctor_group.members:
            plan.ctor_group = None
        for group in plan.all_groups():
            for index, member in enumerate(group.members):
                member.index_in_group = index
                if group.multi:
                    member.helper = "%s_%s_%d" % (plan.lua_name, group.cpp_name, index)

    def check_group(self, plan, group):
        # Overloads that read identically from Lua (const/non-const pairs, const char* vs
        # std::string) are one Lua call: keep the first, preferring the non-const one.
        seen = {}
        kept = []
        for member in group.members:
            key = tuple(self.lua_read_key(p) for p in member.params)
            if key in seen:
                other = seen[key]
                if other.returned and not member.returned:
                    kept[kept.index(other)] = member
                    seen[key] = member
                    plan.skipped_members.append(other.skip(
                        "ambiguous overload: same Lua arguments as %s, which has no out arguments" % member.lua_signature()))
                    continue
                if member.returned and not other.returned:
                    plan.skipped_members.append(member.skip(
                        "ambiguous overload: same Lua arguments as %s, which has no out arguments" % other.lua_signature()))
                    continue
                if other.is_const and not member.is_const:
                    kept[kept.index(other)] = member
                    seen[key] = member
                continue
            seen[key] = member
            kept.append(member)
        group.members = kept
        if plan.rule.overloads.get(group.lua_name) == "manual" or plan.rule.overloads.get(group.members[0].name) == "manual":
            reason = "manual dispatch in %s.manual.cpp" % plan.binding
            for member in group.members:
                plan.skipped_members.append(member.skip(reason))
            group.members = []
            return
        by_arity = collections.defaultdict(list)
        for member in group.members:
            for arity in member.arities:
                by_arity[arity].append(member)
        # Candidates Lua cannot tell apart at one argument count lose that count only; each
        # keeps the counts where it is unambiguous (Canvas::createTexture with three numbers).
        for arity, candidates in sorted(by_arity.items()):
            candidates.sort(key=lambda m: self.specificity(m, arity), reverse=True)
            colliding = collections.OrderedDict()
            for i in range(len(candidates)):
                for j in range(i + 1, len(candidates)):
                    if not self.distinguishable(candidates[i], candidates[j], arity, plan):
                        a = candidates[i].lua_signature(arity)
                        b = candidates[j].lua_signature(arity)
                        reason = "ambiguous overload: %s vs %s" % (a, b)
                        colliding.setdefault(candidates[i], reason)
                        colliding.setdefault(candidates[j], reason)
            for member, reason in colliding.items():
                member.arities = [a for a in member.arities if a != arity]
                if member.arities:
                    member.dropped.append((arity, reason))
                else:
                    plan.skipped_members.append(member.skip(reason))
                    group.ambiguous = reason
        group.members = [m for m in group.members if m.status != "skipped"]
        if not group.members:
            return
        # order members for dispatch: by minimum arity, then specificity
        group.members.sort(key=lambda m: (min(m.arities) if m.arities else 0, -self.specificity(m, len(m.params))))

    def lua_read_key(self, param):
        """What Lua sees of a parameter: the read strategy plus the type where it matters."""
        typed = ("value", "value_read", "bound", "bound_ref", "shared_ptr", "special", "table", "enum",
                 "fill_table", "fill_value", "fill_shared_ptr", "in_ptr_value")
        return (param.strategy, param.ref.detail if param.strategy in typed else "", param.nullable)

    def specificity(self, member, arity):
        score = 0
        for param in member.params[:arity]:
            score = score * 8 + self.param_rank(param)
        return score

    def param_rank(self, param):
        strategy = DISPATCH_STRATEGY.get(param.strategy, param.strategy)
        if strategy in ("bound", "bound_ref", "shared_ptr", "special"):
            return 6 + min(self.env.depth(param.ref.detail), 1) if strategy == "bound" else 6
        if strategy in ("value", "value_read"):
            return 6
        if strategy == "table":
            return 5
        if strategy == "string":
            return 4
        if strategy in ("integer", "number", "enum"):
            return 3
        if strategy == "bool":
            return 2
        return 1

    def test_category(self, param):
        strategy = DISPATCH_STRATEGY.get(param.strategy, param.strategy)
        if strategy in ("integer", "number", "enum"):
            return ("number", "")
        if strategy == "string":
            return ("string", "")
        if strategy == "bool":
            return ("boolean", "")
        if strategy == "table":
            return ("table", param.ref.detail)
        if strategy in ("value", "value_read"):
            return ("userdata", param.ref.detail)
        if strategy in ("bound", "bound_ref"):
            return ("userdata", param.ref.detail)
        if strategy == "shared_ptr":
            return ("userdata", param.ref.detail)
        if strategy == "special":
            return ("userdata", param.ref.detail)
        return ("any", "")

    def distinguishable(self, a, b, arity, plan):
        for index in range(arity):
            pa, pb = a.params[index], b.params[index]
            ca, cb = self.test_category(pa), self.test_category(pb)
            if ca[0] == "optional" or cb[0] == "optional" or ca[0] == "any" or cb[0] == "any":
                continue
            if ca[0] != cb[0]:
                if pa.nullable and pb.nullable:
                    continue
                return True
            if ca[0] == "userdata" and ca[1] != cb[1]:
                return True
            if ca[0] == "table" and ca[1] != cb[1]:
                fa = set(self.config.tables.get(ca[1], {}).get("fields", []))
                fb = set(self.config.tables.get(cb[1], {}).get("fields", []))
                if fa != fb:
                    plan.needs_has_field = True
                    return True
        return False

    # Includes

    def finish_includes(self, plan):
        env = self.env
        refs = []
        for member in plan.bound_members():
            refs.append(member.ret)
            refs.extend(p.ref for p in member.params)
            refs.extend(p.ref for p in member.returned)
        for field in plan.fields + plan.constants:
            refs.append(field.ref)
        for ref in refs:
            if ref is None:
                continue
            self.include_for_ref(plan, ref)
        if plan.parent:
            binding = env.binding_of(plan.parent)
            if binding:
                plan.includes.add(binding[1])
        if plan.kind == "shared_ptr" and plan.element:
            binding = env.binding_of(plan.element)
            if binding:
                plan.includes.add(binding[1])
        own = "%s/%s.h" % (self.config.source_dir_relative[len("src/"):], plan.binding)
        plan.includes.discard(own)

    def include_for_ref(self, plan, ref):
        env = self.env
        cat = ref.category
        if cat == "bound":
            binding = env.binding_of(ref.detail)
            if binding:
                plan.includes.add(binding[1])
        elif cat == "value":
            binding = env.binding_of(ref.detail)
            if binding:
                plan.includes.add(binding[1])
            for kind, source in self.converting_sources(ref.detail):
                if kind in ("userdata", "table") and source.category == "value":
                    sbinding = env.binding_of(source.detail)
                    if sbinding:
                        plan.includes.add(sbinding[1])
        elif cat == "shared_ptr":
            plan.includes.add(env.shared_ptr_binding(ref.detail)[1])
        elif cat == "special":
            header = self.config.special[ref.detail].get("header")
            if header:
                plan.includes.add(header)


def first_real_base_index(record, config):
    for index, base in enumerate(record.get("bases", [])):
        if not config.is_ignored_base(base.get("name", "")):
            return index
    return -1


def template_arguments(spelling):
    """``Singleton<ClipboardManager>`` -> ["ClipboardManager"]; [] when the spelling has none."""
    start = spelling.find("<")
    if start < 0 or not spelling.rstrip().endswith(">"):
        return []
    inner = spelling[start + 1:spelling.rstrip().rfind(">")]
    args, depth, current = [], 0, ""
    for char in inner:
        if char == "<":
            depth += 1
        elif char == ">":
            depth -= 1
        if char == "," and depth == 0:
            args.append(current.strip())
            current = ""
            continue
        current += char
    if current.strip():
        args.append(current.strip())
    return args


def substitute(record, substitutions, template_name="", params=()):
    """Replace template parameter names in a method/field record (SharedPtr<T> -> SharedPtr<Material>).

    params are the declaring template's parameters in order: libclang spells a dependent
    template argument by position (TPoint<type-parameter-0-0>), not by name."""
    def positional(match):
        index = int(match.group(2))
        if match.group(1) == "0" and index < len(params) and params[index] in substitutions:
            return substitutions[params[index]]
        return match.group(0)

    def fix_type(info):
        if not isinstance(info, dict):
            return info
        info = dict(info)
        if params and info.get("template_args"):
            info["template_args"] = [re.sub(r"type-parameter-(\d+)-(\d+)", positional, arg)
                                     for arg in info["template_args"]]
        spelling = info.get("type", "")
        if template_name and info.get("base") == template_name and not info.get("template_args"):
            # A dependent SharedPtr<T> inside the template reports no template arguments.
            info["template_args"] = list(substitutions.values())
        for param, value in substitutions.items():
            spelling = re.sub(r"\b%s\b" % re.escape(param), value, spelling)
            if info.get("canonical", "") == param or re.sub(r"\b(const|&|\*)\b", "", info.get("canonical", "")).strip() == param:
                info["base"] = value
                info["base_kind"] = "class"
            if info.get("base", "") == "":
                bare = re.sub(r"\bconst\b", "", spelling).replace("&", "").replace("*", "").strip()
                if bare == value:
                    info["base"] = value
                    info["base_kind"] = "class"
            if "template_args" in info:
                info["template_args"] = [re.sub(r"\b%s\b" % re.escape(param), value, a) for a in info["template_args"]]
        info["type"] = spelling
        info["canonical"] = spelling if info.get("base") in substitutions.values() and not info.get("template_args") else info.get("canonical", spelling)
        if "pointee_canonical" in info:
            for param, value in substitutions.items():
                info["pointee_canonical"] = re.sub(r"\b%s\b" % re.escape(param), value, info["pointee_canonical"])
        return info

    result = dict(record)
    if "return" in result:
        result["return"] = fix_type(result["return"])
    if "params" in result:
        result["params"] = [fix_type(p) for p in result["params"]]
    if "type" in result and "canonical" in result:
        fixed = fix_type({k: result[k] for k in ("type", "canonical", "base", "base_kind", "pointer", "reference",
                                                "const", "template_args", "pointee_canonical") if k in result})
        result.update(fixed)
    return result


# ---------------------------------------------------------------------------
# Rendering helpers


class Writer:
    def __init__(self):
        self.lines = []

    def line(self, text=""):
        self.lines.append(text)

    def extend(self, lines, indent=0):
        pad = " " * indent
        for text in lines:
            self.lines.append(pad + text if text else "")

    def text(self):
        return "\n".join(self.lines).rstrip("\n") + "\n"


def regenerate_command(config, plan=None, all_classes=False, out_dir=None):
    command = "python tools/bindings/generate.py emit --library %s" % config.name
    if all_classes or plan is None:
        command += " --all"
    else:
        command += " --class %s" % plan.lua_name
    if config.mode == "scaffold":
        command += " --out %s/" % config.scaffold_dir.rstrip("/")
    elif out_dir:
        command += " --out %s/" % str(out_dir).replace("\\", "/").rstrip("/")
    return command


def banner_lines(config, plan, models_dir, all_classes=False, out_dir=None):
    template = BANNER_SCAFFOLD if config.mode == "scaffold" else BANNER_MANAGED
    lines = [template.format(command=regenerate_command(config, plan, all_classes, out_dir))]
    if plan is not None:
        kind = "template" if plan.kind == "shared_ptr" else plan.record.get("kind", "class")
        source_type = plan.wrapped if plan.kind != "shared_ptr" else plan.wrapped
        lines.append("// Source: %s%s %s %s" % (config.include_prefix, plan.header, kind, source_type))
    model_rel = (pathlib.Path(models_dir) / (config.name + ".json"))
    try:
        model_rel = model_rel.resolve().relative_to(pathlib.Path(config.project_root).resolve())
    except ValueError:
        pass
    lines.append("// Model: %s" % str(model_rel).replace("\\", "/"))
    return lines


class Renderer:
    def __init__(self, env, plan, models_dir=MODELS_DIR, out_dir=None):
        self.env = env
        self.config = env.config
        self.plan = plan
        self.models_dir = models_dir
        self.out_dir = out_dir
        self.exceptions = self.config.exceptions
        self.table_spec = self.config.tables.get(plan.qualified) if plan.is_table else None

    # Small helpers

    def receiver_type(self):
        return cpp03(self.plan.wrapped)

    def meta_expr(self, qualified):
        binding = self.env.binding_of(qualified)
        if binding:
            return binding[2]
        return '"%s"' % qualified

    def shared_meta_expr(self, typedef):
        return self.env.shared_ptr_binding(typedef)[2]

    def check_hook(self, qualified):
        """Polymorphic check template for a class, if one of its bases configures it."""
        for base, spec in self.config.polymorphic_push.items():
            if spec.get("check") and self.env.derives_from(qualified, base):
                return spec["check"].replace("{type}", cpp03(qualified))
        return None

    def push_hook(self, qualified):
        spec = self.config.polymorphic_push.get(qualified)
        if spec:
            return spec["push"]
        for base, spec in self.config.polymorphic_push.items():
            if spec.get("derived") and self.env.derives_from(qualified, base):
                return spec["push"]
        return None

    # Argument reading

    def read_param(self, param, idx, lines, strict=True):
        """Append lines declaring the local for ``param`` read from stack index ``idx``."""
        ref = param.ref
        strategy = param.strategy
        local = cpp03(value_spelling(ref.spelling))
        name = param.name
        if strategy == "bool":
            lines.append("bool %s = lua_toboolean(L, %d) != 0;" % (name, idx))
        elif strategy == "enum" and ref.detail in self.config.enum_structs:
            struct = cpp03(ref.detail)
            lines.append("%s %s = %s((%s::Enum)luaL_checkinteger(L, %d));" % (struct, name, struct, struct, idx))
        elif strategy in ("integer", "enum"):
            lines.append("%s %s = (%s)luaL_checkinteger(L, %d);" % (local, name, local, idx))
        elif strategy == "number":
            lines.append("%s %s = (%s)luaL_checknumber(L, %d);" % (local, name, local, idx))
        elif strategy == "string":
            spec = self.config.strings.get(ref.detail) or next(iter(self.config.strings.values()))
            # A string class parameter gets a local of that class, so overload resolution sees the
            # declared type: a const char* would prefer a bool overload over std::string.
            declared = "const char*" if ref.detail == "const char*" else local
            lines.append("%s %s = %s;" % (declared, name, spec["read"].format(idx=idx)))
        elif strategy == "table":
            spec = self.config.tables[ref.detail]
            lines.append("%s %s;" % (cpp03(ref.detail), name))
            lines.append("%s(L, %d, %s);" % (spec["check"], idx, name))
        elif strategy == "value":
            lines.append("%s %s = *checkObject<%s>(L, %d, %s);" % (cpp03(ref.detail), name, cpp03(ref.detail), idx, self.meta_expr(ref.detail)))
        elif strategy == "value_read":
            binding = self.env.binding_of(ref.detail)[0]
            lines.append("%s %s;" % (cpp03(ref.detail), name))
            lines.append('if (!%s::read(L, %d, %s)) return luaL_argerror(L, %d, "%s");'
                         % (binding, idx, name, idx, self.accepted_description(ref.detail)))
        elif strategy == "shared_ptr":
            lines.append("%s %s = *checkObject<%s>(L, %d, %s);" % (cpp03(ref.value_type()), name, cpp03(ref.pointee_spelling()), idx, self.shared_meta_expr(ref.detail)))
        elif strategy == "special":
            spec = self.config.special[ref.detail]
            lines.append("%s %s = *checkObject<%s>(L, %d, %s::getMetatableName());" % (cpp03(ref.detail), name, cpp03(ref.detail), idx, spec["binding"]))
        elif strategy == "bound":
            hook = self.check_hook(ref.detail)
            read = ("%s(L, %d)" % (hook, idx)) if hook else "checkObject<%s>(L, %d, %s)" % (cpp03(ref.detail), idx, self.meta_expr(ref.detail))
            if param.nullable:
                lines.append("%s* %s = lua_isnoneornil(L, %d) ? nullptr : %s;" % (cpp03(ref.detail), name, idx, read))
            else:
                lines.append("%s* %s = %s;" % (cpp03(ref.detail), name, read))
        elif strategy == "bound_ref":
            hook = self.check_hook(ref.detail)
            read = ("%s(L, %d)" % (hook, idx)) if hook else "checkObject<%s>(L, %d, %s)" % (cpp03(ref.detail), idx, self.meta_expr(ref.detail))
            lines.append("%s* %s = %s;" % (cpp03(ref.detail), name, read))
        elif strategy == "fill_value":
            lines.append("%s* %s = checkObject<%s>(L, %d, %s);" % (cpp03(ref.detail), name, cpp03(ref.detail), idx, self.meta_expr(ref.detail)))
        elif strategy == "fill_shared_ptr":
            pointee = cpp03(ref.pointee_spelling())
            lines.append("%s* %s = checkObject<%s>(L, %d, %s);" % (pointee, name, pointee, idx, self.shared_meta_expr(ref.detail)))
        elif strategy == "fill_table":
            spec = self.config.tables[ref.detail]
            lines.append("%s %s;" % (cpp03(ref.detail), name))
            lines.append("%s(L, %d, %s);" % (spec["check"], idx, name))
        elif strategy == "array":
            element = self.array_element(ref)
            item = ParamPlan(element, "item", None, [], "bound")
            lines.append("%s %s;" % (cpp03(ref.detail), name))
            lines.append("luaL_checktype(L, %d, LUA_TTABLE);" % idx)
            lines.append("for (int i = 1, n = (int)lua_objlen(L, %d); i <= n; ++i)" % idx)
            lines.append("{")
            lines.append("    lua_rawgeti(L, %d, i);" % idx)
            inner = []
            self.read_param(item, -1, inner)
            lines.extend("    " + text for text in inner)
            lines.append("    %s.push_back(item);" % name)
            lines.append("    lua_pop(L, 1);")
            lines.append("}")
        elif strategy == "in_ptr_value":
            read = "checkObject<%s>(L, %d, %s)" % (cpp03(ref.detail), idx, self.meta_expr(ref.detail))
            if param.nullable:
                lines.append("const %s* %s = lua_isnoneornil(L, %d) ? nullptr : %s;" % (cpp03(ref.detail), name, idx, read))
            else:
                lines.append("const %s* %s = %s;" % (cpp03(ref.detail), name, read))
        else:
            raise EmitError("no reader for strategy %s" % strategy)

    def array_element(self, ref):
        """TypeRef of a Lua array's element (MyGUI::Widget * for MyGUI::VectorWidgetPtr)."""
        element = self.config.lua_arrays[ref.detail]["element"]
        bare = element.replace("*", "").strip()
        return TypeRef({"type": element, "canonical": element, "base": bare, "base_kind": "class",
                        "pointer": element.count("*")}, self.env, self.plan.qualified)

    def default_init(self, ref, inner):
        if inner == "enum" and ref.detail in self.config.enum_structs:
            return ""
        if inner in ("integer", "enum"):
            return " = (%s)0" % cpp03(value_spelling(ref.spelling).replace("*", "").strip())
        if inner == "number":
            return " = 0"
        if inner == "bool":
            return " = false"
        return ""

    def accepted_description(self, value_type):
        names = [self.env.lua_type_of(value_type)]
        for kind, source in Planner(self.env).converting_sources(value_type):
            if kind in ("userdata", "table"):
                names.append(source.lua_name() if kind == "table" else self.env.lua_type_of(source.detail))
            else:
                names.append(kind if kind != "integer" else "number")
        seen = []
        for name in names:
            if name not in seen:
                seen.append(name)
        return " or ".join(seen) + " expected"

    def call_argument(self, param):
        strategy = param.strategy
        if strategy == "bound_ref":
            return "*" + param.name
        if strategy in ("fill_value", "fill_shared_ptr"):
            return param.name if param.ref.pointer else "*" + param.name
        if strategy == "fill_table" or strategy.startswith("ret_"):
            return "&" + param.name if param.ref.pointer else param.name
        return param.name

    # Return pushing

    def push_lines(self, ref, expr, lines):
        """Append lines pushing ``expr`` of type ``ref``; returns the number of Lua values pushed."""
        cat = ref.category
        if cat == "void":
            return 0
        if cat == "bool":
            lines.append("lua_pushboolean(L, %s ? 1 : 0);" % expr)
        elif cat == "enum" and ref.detail in self.config.enum_structs:
            lines.append("lua_pushinteger(L, (lua_Integer)(%s).getValue());" % expr)
        elif cat in ("integer", "enum"):
            lines.append("lua_pushinteger(L, (lua_Integer)%s);" % expr)
        elif cat == "number":
            lines.append("lua_pushnumber(L, (lua_Number)%s);" % expr)
        elif cat == "string":
            if ref.detail == "const char*":
                lines.append('lua_pushstring(L, %s ? %s : "");' % (expr, expr))
            else:
                spec = self.config.strings.get(ref.detail) or next(iter(self.config.strings.values()))
                lines.append(spec["push"].format(expr=expr))
        elif cat == "table":
            lines.append("%s(L, %s);" % (self.config.tables[ref.detail]["push"], expr))
        elif cat == "value":
            lines.append("pushValue<%s>(L, %s, %s);" % (cpp03(ref.detail), expr, self.meta_expr(ref.detail)))
        elif cat == "shared_ptr":
            lines.append("pushValue<%s>(L, %s, %s);" % (cpp03(ref.pointee_spelling()), expr, self.shared_meta_expr(ref.detail)))
        elif cat == "special":
            lines.append(self.config.special[ref.detail]["push"].format(expr=expr).replace("return ", ""))
        elif cat == "bound":
            hook = self.push_hook(ref.detail)
            if ref.pointer:
                pointer = "const_cast<%s*>(%s)" % (cpp03(ref.detail), expr) if ref.const else expr
            elif ref.const:
                pointer = "const_cast<%s*>(&%s)" % (cpp03(ref.detail), expr)
            else:
                pointer = "&%s" % expr
            if hook:
                lines.append("%s(L, %s);" % (hook, pointer))
            else:
                lines.append("pushObject<%s>(L, %s, %s);" % (cpp03(ref.detail), pointer, self.meta_expr(ref.detail)))
        elif cat == "array":
            element = self.array_element(ref)
            lines.append("lua_createtable(L, (int)%s.size(), 0);" % expr)
            lines.append("for (size_t i = 0; i < %s.size(); ++i)" % expr)
            lines.append("{")
            inner = []
            self.push_lines(element, "%s[i]" % expr, inner)
            lines.extend("    " + text for text in inner)
            lines.append("    lua_rawseti(L, -2, (int)i + 1);")
            lines.append("}")
        elif cat == "lightuserdata":
            lines.append("if (!%s) lua_pushnil(L); else lua_pushlightuserdata(L, (void*)%s);" % (expr, expr))
        elif cat == "pair":
            # std::pair keeps its C++ shape: a table with first and second.
            first, second = ref.pair_elements()
            lines.append("lua_createtable(L, 0, 2);")
            self.push_lines(first, "%s.first" % expr, lines)
            lines.append('lua_setfield(L, -2, "first");')
            self.push_lines(second, "%s.second" % expr, lines)
            lines.append('lua_setfield(L, -2, "second");')
        else:
            raise EmitError("cannot push %s" % ref.spelling)
        return 1

    def result_declaration(self, ref, call):
        """Declaration of a local holding the call result."""
        if ref.category == "string" and ref.detail != "const char*":
            if ref.reference:
                return "const %s& result = %s;" % (cpp03(value_spelling(ref.spelling)), call)
            return "%s result = %s;" % (cpp03(value_spelling(ref.spelling)), call)
        if ref.category in ("bound", "value", "table", "shared_ptr", "special") and ref.reference:
            const = "const " if ref.const else ""
            return "%s%s& result = %s;" % (const, cpp03(value_spelling(ref.spelling)), call)
        if ref.category == "bound" and ref.pointer and ref.const:
            # const Camera* getLodCamera(): keep the constness here, the push const_casts it away.
            return "const %s result = %s;" % (cpp03(ref.value_type()), call)
        return "%s result = %s;" % (cpp03(ref.value_type()), call)

    def returns_receiver(self, member):
        """An assignment operator returning a reference to its own value or table type: the
        call returns the Lua object it was made on (argument 1), as C++ returns *this, instead
        of pushing a copy of the result."""
        record = member.record
        if member.kind != "method" or not record.get("operator") or record.get("conversion"):
            return False
        ret = member.ret
        symbol = record["name"][len("operator"):].strip()
        return (symbol in ASSIGNMENT_OPERATORS and ret.reference == "lvalue" and not ret.const
                and not ret.is_pointer and ret.category in ("value", "table") and ret.detail == self.plan.wrapped)

    # Bodies

    def member_body(self, member, arity, base_index, lines):
        """Lines reading ``arity`` arguments from ``base_index`` and performing the call plus pushes."""
        plan = self.plan
        for position in range(arity):
            self.read_param(member.params[position], base_index + position, lines)
        args = ", ".join(self.call_argument(p) for p in member.params[:arity])
        call = self.call_expression(member, args)
        self._call_at_arity(member, arity, base_index, lines)

    def call_expression(self, member, args):
        plan = self.plan
        record = member.record
        if member.kind == "ctor":
            return "%s(%s)" % (self.receiver_type(), args)
        if member.kind == "static":
            owner = member.declared_in if not plan.kind == "shared_ptr" else plan.wrapped
            declaring = self.env.model["classes"].get(member.declared_in, {})
            if declaring.get("template_params") and plan.kind != "shared_ptr":
                # A static of a templated base (MyGUI::Singleton<T>::getInstance) is called
                # through the class that instantiates it.
                owner = plan.qualified
            return "%s::%s(%s)" % (cpp03(owner), member.name, args)
        if record.get("operator") and not record.get("conversion"):
            symbol = record["name"][len("operator"):].strip()
            operands = len(member.params)
            receiver = "self" if plan.local_receiver else "(*self)"
            if symbol == "[]":
                return "%s[%s]" % (receiver, args)
            if operands == 0:
                return "%s%s" % (symbol, receiver)
            return "%s %s %s" % (receiver, symbol, args)
        if record.get("conversion"):
            receiver = "self" if plan.local_receiver else "(*self)"
            return "static_cast<%s>(%s)" % (cpp03(member.ret.value_type()), receiver)
        accessor = "self." if plan.local_receiver else "self->"
        return "%s%s(%s)" % (accessor, member.name, args)

    def construct_lines(self, call):
        plan = self.plan
        # "constructed" cannot collide with a constructor parameter name such as IdString(uint32 value).
        if plan.is_table:
            spec = self.table_spec
            return "%s constructed = %s;\n%s(L, constructed);" % (self.receiver_type(), call, spec["push"])
        return "%s constructed = %s;\npushValue<%s>(L, constructed, %s::getMetatableName());" % (
            self.receiver_type(), call, self.receiver_type(), plan.binding)

    def wrap_exceptions(self, member_label, body_lines, out):
        """Wrap body lines in try/catch when the library configures an exception type."""
        if not self.exceptions:
            out.extend(body_lines)
            return
        out.append("std::string error;")
        out.append("try")
        out.append("{")
        out.extend("    " + text if text else "" for text in body_lines)
        out.append("}")
        out.append("catch (const %s& e)" % self.exceptions)
        out.append("{")
        describe = "e.getFullDescription()" if self.exceptions.endswith("Exception") and self.exceptions.startswith("Ogre") else "e.what()"
        out.append("    error = %s;" % describe)
        out.append("}")
        out.append('return luaL_error(L, "%s: %%s", error.c_str());' % member_label)

    def arity_ladder(self, member, base_index, lines):
        """Read required params, then nest optional ones from the lowest arity upward."""
        arities = member.arities
        if len(arities) == 1:
            self.member_body(member, arities[0], base_index, lines)
            return
        lowest = arities[0]
        for position in range(lowest):
            self.read_param(member.params[position], base_index + position, lines)
        self._ladder_level(member, lowest, arities, base_index, lines)

    def _ladder_level(self, member, arity, arities, base_index, lines):
        higher = [a for a in arities if a > arity]
        if higher:
            next_arity = higher[0]
            lines.append("if (argc >= %d)" % next_arity)
            lines.append("{")
            inner = []
            for position in range(arity, next_arity):
                self.read_param(member.params[position], base_index + position, inner)
            self._ladder_level(member, next_arity, arities, base_index, inner)
            lines.extend("    " + text if text else "" for text in inner)
            lines.append("}")
        self._call_at_arity(member, arity, base_index, lines)

    def member_statement(self, member, statement):
        """A before_call or after_call statement with each header argument name replaced by the
        name of its generated local, outside string literals."""
        statement = statement.strip()
        renames = [(p.header_name, p.name) for p in member.params + member.returned
                   if p.header_name != p.name and p.header_name not in STATEMENT_LOCALS]
        if not renames:
            return statement
        pieces, last = [], 0
        for literal in STRING_LITERAL.finditer(statement):
            pieces.append((statement[last:literal.start()], True))
            pieces.append((literal.group(0), False))
            last = literal.end()
        pieces.append((statement[last:], True))
        out = []
        for piece, is_code in pieces:
            if is_code:
                for header, local in renames:
                    piece = re.sub(r"(?<![\w.>:])%s\b" % re.escape(header), local, piece)
            out.append(piece)
        return "".join(out)

    def _call_at_arity(self, member, arity, base_index, lines):
        statement = self.plan.rule.before_call.get(member.name)
        if statement:
            lines.append(self.member_statement(member, statement))
        returned = member.returned if arity == len(member.params) else []
        for param in returned:
            local = cpp03(value_spelling(param.ref.spelling).replace("*", "").strip())
            lines.append("%s %s%s;" % (local, param.name, self.default_init(param.ref, param.strategy[4:])))
        args = ", ".join(self.call_argument(p) for p in member.params[:arity] + returned)
        call = self.call_expression(member, args)
        ret = member.ret
        pushed = 0
        if member.kind == "ctor":
            for text in self.construct_lines(call).split("\n"):
                lines.append(text)
            pushed = 1
        elif ret.is_void:
            lines.append("%s;" % call)
            self.after_call_lines(member, lines)
        elif self.returns_receiver(member):
            lines.append("%s;" % call)
            self.after_call_lines(member, lines)
            lines.append("lua_pushvalue(L, 1);")
            pushed = 1
        else:
            lines.append(self.result_declaration(ret, call))
            self.after_call_lines(member, lines)
            pushed = self.push_lines(ret, "result", lines)
        if self.plan.is_table and member.kind == "method" and not member.is_const:
            lines.append("%s_store(L, 1, self);" % self.plan.lua_name)
        for position in range(arity):
            param = member.params[position]
            if param.strategy == "fill_table":
                store = self.config.tables[param.ref.detail]["store"]
                lines.append("%s(L, %d, %s);" % (store, base_index + position, param.name))
        for param in returned:
            pushed += self.push_lines(param.ref, param.name, lines)
        lines.append("return %d;" % pushed)

    def after_call_lines(self, member, lines):
        statement = self.plan.rule.after_call.get(member.name)
        if statement:
            lines.append(self.member_statement(member, statement))

    def member_label(self, member):
        return "%s::%s" % (member.declared_in if self.plan.kind != "shared_ptr" else self.plan.wrapped, member.name)

    # Tests for dispatch

    def param_test(self, param, idx, exact=True, competitors=()):
        ref = param.ref
        strategy = DISPATCH_STRATEGY.get(param.strategy, param.strategy)
        if strategy in ("integer", "number", "enum"):
            return "lua_type(L, %d) == LUA_TNUMBER" % idx
        if strategy == "string":
            return "lua_type(L, %d) == LUA_TSTRING" % idx
        if strategy == "array":
            return "lua_istable(L, %d)" % idx
        if strategy == "bool":
            return "lua_type(L, %d) == LUA_TBOOLEAN" % idx
        if strategy == "table":
            test = "lua_istable(L, %d)" % idx
            own = set(self.config.tables[ref.detail]["fields"])
            for other in competitors:
                if other == ref.detail:
                    continue
                theirs = set(self.config.tables.get(other, {}).get("fields", []))
                if own - theirs:
                    field = sorted(own - theirs)[0]
                    test += ' && tableHasField(L, %d, "%s")' % (idx, field)
                elif theirs - own:
                    field = sorted(theirs - own)[0]
                    test += ' && !tableHasField(L, %d, "%s")' % (idx, field)
            return test
        if strategy in ("value", "value_read"):
            test = "testObject<%s>(L, %d, %s) != nullptr" % (cpp03(ref.detail), idx, self.meta_expr(ref.detail))
            if strategy == "value_read" and not exact:
                alternatives = [test]
                for kind, source in Planner(self.env).converting_sources(ref.detail):
                    if kind == "userdata":
                        alternatives.append("testObject<%s>(L, %d, %s) != nullptr" % (cpp03(source.detail), idx, self.meta_expr(source.detail)))
                    elif kind == "table":
                        alternatives.append("lua_istable(L, %d)" % idx)
                    elif kind == "string":
                        alternatives.append("lua_type(L, %d) == LUA_TSTRING" % idx)
                    else:
                        alternatives.append("lua_type(L, %d) == LUA_TNUMBER" % idx)
                return "(" + " || ".join(alternatives) + ")"
            return test
        if strategy == "shared_ptr":
            return "testObject<%s>(L, %d, %s) != nullptr" % (cpp03(ref.pointee_spelling()), idx, self.shared_meta_expr(ref.detail))
        if strategy == "special":
            return "testObject<%s>(L, %d, %s::getMetatableName()) != nullptr" % (cpp03(ref.detail), idx, self.config.special[ref.detail]["binding"])
        if strategy in ("bound", "bound_ref"):
            test = "testObject<%s>(L, %d, %s) != nullptr" % (cpp03(ref.detail), idx, self.meta_expr(ref.detail))
            if param.nullable:
                return "(lua_isnoneornil(L, %d) || %s)" % (idx, test)
            return test
        return None

    def table_competitors(self, member, position, group):
        competitors = []
        for other in group.members:
            if other is member or position >= len(other.params):
                continue
            if other.params[position].strategy == "table":
                competitors.append(other.params[position].ref.detail)
        return competitors

    def candidate_condition(self, member, arity, base_index, group):
        parts = ["argc == %d" % arity]
        for position in range(arity):
            param = member.params[position]
            test = self.param_test(param, base_index + position, competitors=self.table_competitors(member, position, group))
            if test:
                parts.append(test)
        return " && ".join(parts)

    def relaxed_condition(self, member, arity, base_index, group):
        """Second-pass condition accepting implicit conversions no exact candidate covers, or None."""
        parts = ["argc == %d" % arity]
        gained = False
        planner = Planner(self.env)
        for position in range(arity):
            param = member.params[position]
            idx = base_index + position
            if param.strategy != "value_read":
                test = self.param_test(param, idx, competitors=self.table_competitors(member, position, group))
                if test:
                    parts.append(test)
                continue
            covered = set()
            for other in group.members:
                if other is member or position >= len(other.params) or arity not in other.arities:
                    continue
                strategy = other.params[position].strategy
                detail = other.params[position].ref.detail
                if strategy in ("value", "value_read", "bound", "bound_ref", "shared_ptr", "special"):
                    covered.add(("userdata", detail))
                elif strategy == "table":
                    covered.add(("table", detail))
                elif strategy == "string":
                    covered.add(("string", ""))
                elif strategy in ("integer", "number", "enum"):
                    covered.add(("number", ""))
            alternatives = [self.param_test(param, idx)]
            for kind, source in planner.converting_sources(param.ref.detail):
                if kind == "userdata":
                    key, test = ("userdata", source.detail), "testObject<%s>(L, %d, %s) != nullptr" % (cpp03(source.detail), idx, self.meta_expr(source.detail))
                elif kind == "table":
                    key, test = ("table", source.detail), "lua_istable(L, %d)" % idx
                elif kind == "string":
                    key, test = ("string", ""), "lua_type(L, %d) == LUA_TSTRING" % idx
                else:
                    key, test = ("number", ""), "lua_type(L, %d) == LUA_TNUMBER" % idx
                if key in covered:
                    continue
                alternatives.append(test)
                gained = True
            parts.append("(" + " || ".join(alternatives) + ")" if len(alternatives) > 1 else alternatives[0])
        return " && ".join(parts) if gained else None

    # Function rendering

    def render_group_function(self, group, out):
        plan = self.plan
        base_index = 1 if group.kind == "static" else 2
        is_instance = group.kind == "method"
        if not group.multi:
            member = group.members[0]
            out.append(member.provenance())
            out.append("int %s::%s(lua_State* L)" % (plan.binding, group.cpp_name))
            out.append("{")
            body = []
            if is_instance:
                body.extend(self.receiver_lines())
            if len(member.arities) > 1:
                body.append("int argc = lua_gettop(L)%s;" % ("" if base_index == 1 else " - 1"))
            inner = []
            self.arity_ladder(member, base_index, inner)
            wrapped = []
            self.wrap_exceptions(self.member_label(member), inner, wrapped)
            body.extend(wrapped)
            out.extend("    " + text if text else "" for text in body)
            out.append("}")
            out.append("")
            return
        # helpers, one per overload
        receiver = self.receiver_type()
        for member in group.members:
            out.append(member.provenance())
            if is_instance:
                self_param = ("%s& self" % receiver) if plan.local_receiver else ("%s* self" % receiver)
                out.append("static int %s(lua_State* L, %s, int argc)" % (member.helper, self_param))
            else:
                out.append("static int %s(lua_State* L, int argc)" % member.helper)
            out.append("{")
            inner = []
            self.arity_ladder(member, base_index, inner)
            body = []
            self.wrap_exceptions(self.member_label(member), inner, body)
            if len(member.arities) == 1:
                body.insert(0, "(void)argc;")
            out.extend("    " + text if text else "" for text in body)
            out.append("}")
            out.append("")
        forms = [m.lua_signature() for m in group.members]
        out.append("// Overloads: %s." % join_and(forms))
        out.append("int %s::%s(lua_State* L)" % (plan.binding, group.cpp_name))
        out.append("{")
        body = []
        if is_instance:
            body.extend(self.receiver_lines())
        body.append("int argc = lua_gettop(L)%s;" % ("" if base_index == 1 else " - 1"))
        self_arg = "self, " if is_instance else ""
        for member in group.members:
            for arity in member.arities:
                condition = self.candidate_condition(member, arity, base_index, group)
                body.append("if (%s) return %s(L, %sargc);" % (condition, member.helper, self_arg))
        for member in group.members:
            for arity in member.arities:
                condition = self.relaxed_condition(member, arity, base_index, group)
                if condition:
                    body.append("if (%s) return %s(L, %sargc);" % (condition, member.helper, self_arg))
        label = self.member_label(group.members[0]) if group.kind != "ctor" else plan.lua_type
        body.append('return luaL_error(L, "%s: no matching overload; expected %s");' % (label, " or ".join(forms).replace('"', "'")))
        out.extend("    " + text if text else "" for text in body)
        out.append("}")
        out.append("")

    def receiver_lines(self):
        plan = self.plan
        if plan.is_enum_struct:
            struct = self.receiver_type()
            return ["%s self((%s::Enum)luaL_checkinteger(L, 1));" % (struct, struct)]
        if plan.is_table:
            spec = self.table_spec
            return ["%s self;" % self.receiver_type(), "%s(L, 1, self);" % spec["check"]]
        # Managed libraries expose getInstance as a class static, and the file-static getters,
        # setters and overload helpers sit outside the class scope; scaffolds keep a file-static one.
        accessor = "getInstance" if self.config.mode == "scaffold" else "%s::getInstance" % plan.binding
        return ["%s* self = %s(L, 1);" % (self.receiver_type(), accessor)]

    def receiver_test(self, idx):
        plan = self.plan
        if plan.is_enum_struct:
            return "lua_type(L, %d) == LUA_TNUMBER" % idx
        if plan.is_table:
            return "lua_istable(L, %d)" % idx
        return "testObject<%s>(L, %d, %s::getMetatableName()) != nullptr" % (self.receiver_type(), idx, plan.binding)

    def meta_function_name(self, group):
        """Metamethod entry for an arithmetic operator: the method itself, or a wrapper when
        a free operator accepts the class as the right operand (number * Vector3)."""
        if group.lua_name in self.plan.reversed:
            return "%s_meta_%s" % (self.plan.lua_name, group.lua_name[len("operator_"):])
        return "%s::%s" % (self.plan.binding, group.cpp_name)

    def render_reversed_meta(self, group, out):
        plan = self.plan
        reversed_forms = plan.reversed.get(group.lua_name)
        if not reversed_forms:
            return
        symbol = group.members[0].record["name"][len("operator"):].strip()
        out.append("// %s with the %s on the right: %s" % (
            group.members[0].metamethod, plan.lua_type,
            ", ".join("%s::%s(%s, %s)" % (self.config.namespace or "", free["name"], free["params"][0].get("type"), free["params"][1].get("type"))
                      for _, _, free in reversed_forms)))
        out.append("static int %s(lua_State* L)" % self.meta_function_name(group))
        out.append("{")
        out.append("    if (%s) return %s::%s(L);" % (self.receiver_test(1), plan.binding, group.cpp_name))
        for lhs, ret, free in reversed_forms:
            test = self.param_test(lhs, 1)
            out.append("    if (%s && %s)" % (test, self.receiver_test(2)))
            out.append("    {")
            body = []
            self.read_param(lhs, 1, body)
            if plan.is_table:
                body.append("%s rhs;" % self.receiver_type())
                body.append("%s(L, 2, rhs);" % self.table_spec["check"])
                rhs = "rhs"
            else:
                accessor = "getInstance" if self.config.mode == "scaffold" else "%s::getInstance" % self.plan.binding
                body.append("%s* rhs = %s(L, 2);" % (self.receiver_type(), accessor))
                rhs = "(*rhs)"
            call = "%s %s %s" % (self.call_argument(lhs), symbol, rhs)
            body.append(self.result_declaration(ret, call))
            pushed = self.push_lines(ret, "result", body)
            body.append("return %d;" % pushed)
            out.extend("        " + text for text in body)
            out.append("    }")
        out.append('    return luaL_error(L, "%s: unsupported operands for %s");' % (plan.lua_type, symbol))
        out.append("}")
        out.append("")

    # Fields

    def render_field_accessors(self, out):
        plan = self.plan
        for field in plan.fields:
            ref = field.ref
            fast = next((elem for f, elem in plan.fast_arrays if f is field), None)
            out.append("// %s::%s: %s  [%s:%d]" % (field.declared_in, field.name, ref.spelling, plan.header, field.line))
            out.append("static int %s_get_%s(lua_State* L)" % (plan.lua_name, field.name))
            out.append("{")
            body = list(self.receiver_lines())
            access = ("self." if plan.is_table else "self->") + field.name
            if fast:
                array_type = cpp03("Ogre::FastArray<%s>" % fast)
                body.append('return pushObject<%s>(L, const_cast<%s*>(&(%s)), "%s");' % (array_type, array_type, access, array_type))
            else:
                lines = []
                pushed = self.push_lines(ref, access, lines)
                body.extend(lines)
                body.append("return %d;" % pushed)
            out.extend("    " + text for text in body)
            out.append("}")
            out.append("")
            if not field.setter:
                continue
            out.append("static int %s_set_%s(lua_State* L)" % (plan.lua_name, field.name))
            out.append("{")
            body = list(self.receiver_lines())
            if fast:
                array_type = cpp03("Ogre::FastArray<%s>" % fast)
                body.append("if (lua_isnoneornil(L, 2))")
                body.append("{")
                body.append("    %s.clear();" % access)
                body.append("    return 0;")
                body.append("}")
                body.append('%s* source = checkObject<%s>(L, 2, "%s");' % (array_type, array_type, array_type))
                body.append("%s = *source;" % access)
            else:
                param = ParamPlan(ref, "value", None, [], self.setter_strategy(ref), nullable=(ref.category == "bound"))
                lines = []
                self.read_param(param, 2, lines)
                body.extend(lines)
                body.append("%s = %s;" % (access, "value"))
                if plan.is_table:
                    body.append("%s_store(L, 1, self);" % plan.lua_name)
            body.append("return 0;")
            out.extend("    " + text for text in body)
            out.append("}")
            out.append("")

    def setter_strategy(self, ref):
        cat = ref.category
        if cat == "value":
            return "value_read" if Planner(self.env).converting_sources(ref.detail) else "value"
        if cat == "bound":
            return "bound"
        return cat

    # Constants (static data members) through the class table __index

    def render_class_index(self, out):
        plan = self.plan
        if not plan.constants:
            return
        out.append("static int %s_class_index(lua_State* L)" % plan.lua_name)
        out.append("{")
        out.append("    const char* key = lua_tostring(L, 2);")
        out.append('    if (!key) { lua_pushnil(L); return 1; }')
        for field in plan.constants:
            lines = []
            expr = "%s::%s" % (cpp03(field.declared_in), field.name)
            pushed = self.push_lines(field.ref, expr, lines)
            out.append('    if (strcmp(key, "%s") == 0)' % field.name)
            out.append("    {")
            out.extend("        " + text for text in lines)
            out.append("        return %d;" % pushed)
            out.append("    }")
        out.append("    lua_pushnil(L);")
        out.append("    return 1;")
        out.append("}")
        out.append("")

    # Table helpers

    def render_table_helpers(self, out):
        plan = self.plan
        spec = self.table_spec
        receiver = self.receiver_type()
        out.append("static void %s_store(lua_State* L, int idx, const %s& value)" % (plan.lua_name, receiver))
        out.append("{")
        for field in spec["fields"]:
            out.append('    lua_pushnumber(L, (lua_Number)value.%s); lua_setfield(L, idx, "%s");' % (field, field))
        out.append("}")
        out.append("")
        if plan.has_operator_index:
            count = len(spec["fields"])
            out.append("static int %s_index(lua_State* L)" % plan.lua_name)
            out.append("{")
            out.append("    if (lua_type(L, 2) == LUA_TNUMBER)")
            out.append("    {")
            out.append("        %s self;" % receiver)
            out.append("        %s(L, 1, self);" % spec["check"])
            out.append("        int i = (int)lua_tointeger(L, 2);")
            out.append('        if (i < 1 || i > %d) return luaL_error(L, "%s index out of range (1-%d)");' % (count, plan.lua_type, count))
            out.append("        lua_pushnumber(L, (lua_Number)self[(size_t)(i - 1)]);")
            out.append("        return 1;")
            out.append("    }")
            out.append("    return genericPropertyIndex(L);")
            out.append("}")
            out.append("")
            out.append("static int %s_newindex(lua_State* L)" % plan.lua_name)
            out.append("{")
            out.append("    if (lua_type(L, 2) == LUA_TNUMBER)")
            out.append("    {")
            out.append("        %s self;" % receiver)
            out.append("        %s(L, 1, self);" % spec["check"])
            out.append("        int i = (int)lua_tointeger(L, 2);")
            out.append('        if (i < 1 || i > %d) return luaL_error(L, "%s index out of range (1-%d)");' % (count, plan.lua_type, count))
            out.append("        self[(size_t)(i - 1)] = (%s)luaL_checknumber(L, 3);" % self.scalar_field_type())
            out.append("        %s_store(L, 1, self);" % plan.lua_name)
            out.append("        return 0;")
            out.append("    }")
            out.append("    return tablePropertyNewIndex(L);")
            out.append("}")
            out.append("")

    def scalar_field_type(self):
        spec = self.table_spec
        for field in self.plan.record.get("fields", []):
            if field["name"] == spec["fields"][0]:
                return cpp03(value_spelling(field.get("type", "float")))
        return "float"

    def render_has_field(self, out):
        out.append("static bool hasField(lua_State* L, int idx, const char* name)")
        out.append("{")
        out.append("    if (!lua_istable(L, idx)) return false;")
        out.append("    lua_getfield(L, idx, name);")
        out.append("    bool present = !lua_isnil(L, -1);")
        out.append("    lua_pop(L, 1);")
        out.append("    return present;")
        out.append("}")
        out.append("")

    def render_value_read(self, out):
        """RadianBinding::read: accept the value's userdata or any implicit converting source."""
        plan = self.plan
        sources = Planner(self.env).converting_sources(plan.qualified)
        receiver = self.receiver_type()
        out.append("bool %s::read(lua_State* L, int idx, %s& out)" % (plan.binding, receiver))
        out.append("{")
        out.append("    %s* own = testObject<%s>(L, idx, %s::getMetatableName());" % (receiver, receiver, plan.binding))
        out.append("    if (own) { out = *own; return true; }")
        for kind, source in sources:
            if kind == "userdata":
                meta = self.meta_expr(source.detail)
                out.append("    %s* %s = testObject<%s>(L, idx, %s);" % (cpp03(source.detail), source.detail.split("::")[-1].lower(), cpp03(source.detail), meta))
                out.append("    if (%s) { out = %s(*%s); return true; }" % (source.detail.split("::")[-1].lower(), receiver, source.detail.split("::")[-1].lower()))
            elif kind == "table":
                spec = self.config.tables[source.detail]
                out.append("    if (lua_istable(L, idx))")
                out.append("    {")
                out.append("        %s value;" % cpp03(source.detail))
                out.append("        %s(L, idx, value);" % spec["check"])
                out.append("        out = %s(value);" % receiver)
                out.append("        return true;")
                out.append("    }")
            elif kind == "string":
                out.append("    if (lua_type(L, idx) == LUA_TSTRING) { out = %s(lua_tostring(L, idx)); return true; }" % receiver)
            elif kind in ("integer", "number"):
                cast = cpp03(value_spelling(source.spelling))
                out.append("    if (lua_type(L, idx) == LUA_TNUMBER) { out = %s((%s)lua_tonumber(L, idx)); return true; }" % (receiver, cast))
        out.append("    return false;")
        out.append("}")
        out.append("")

    # Skip blocks

    def render_skip_blocks(self, out):
        plan = self.plan
        if plan.skipped_members or any(member.dropped for member in plan.bound_members()):
            out.append("/*")
            out.append("Skipped methods needing manual binding:")
            for member in sorted(plan.skipped_members, key=lambda m: (m.line, m.name)):
                out.append(member.skip_line())
            for member in sorted(list(plan.bound_members()), key=lambda m: (m.line, m.name)):
                for arity, reason in member.dropped:
                    ret = member.record.get("return", {}).get("type", "void")
                    out.append("  line %d: %s %s(...) - %s" % (member.line, ret, member.name, reason))
            out.append("*/")
            out.append("")
        if plan.lightuserdata:
            out.append("/*")
            out.append("LIGHTUSERDATA DEPENDENCIES:")
            out.extend(plan.lightuserdata)
            out.append("*/")
            out.append("")
        if plan.skipped_fields:
            out.append("/*")
            out.append("Skipped properties needing manual binding:")
            for field in sorted(plan.skipped_fields, key=lambda f: (f.line, f.name)):
                out.append(field.skip_line())
            out.append("*/")
            out.append("")

    def render_shared_ptr_eq(self, out):
        """Owned SharedPtr userdata compare by pointee, not by the wrapper copy (plan 4.5)."""
        plan = self.plan
        receiver = self.receiver_type()
        out.append("static int %s_eq(lua_State* L)" % plan.lua_name)
        out.append("{")
        out.append("    %s* a = testObject<%s>(L, 1, %s::getMetatableName());" % (receiver, receiver, plan.binding))
        out.append("    %s* b = testObject<%s>(L, 2, %s::getMetatableName());" % (receiver, receiver, plan.binding))
        out.append("    lua_pushboolean(L, (a && b && a->getPointer() == b->getPointer()) ? 1 : 0);")
        out.append("    return 1;")
        out.append("}")
        out.append("")

    # tostring

    def render_tostring(self, out):
        plan = self.plan
        out.append("int %s::tostring(lua_State* L)" % plan.binding)
        out.append("{")
        if plan.is_table:
            spec = self.table_spec
            out.append("    %s self;" % self.receiver_type())
            out.append("    %s(L, 1, self);" % spec["check"])
            out.append("    char buf[160];")
            fmt = ", ".join("%g" for _ in spec["fields"])
            args = ", ".join("(double)self.%s" % f for f in spec["fields"])
            out.append('    _snprintf(buf, sizeof(buf), "%s(%s)", %s);' % (plan.lua_type, fmt, args))
            out.append("    lua_pushstring(L, buf);")
            out.append("    return 1;")
        else:
            out.append('    return genericTostringPtr(L, "%s", (void*)getInstance(L, 1));' % plan.lua_type)
        out.append("}")
        out.append("")

    # registerBinding

    def render_enum_struct_register(self, out):
        """An enum struct is an integer in Lua: its member functions take the value first and sit
        with its statics on the constant table (MyGUI.Align.isLeft(value))."""
        plan = self.plan
        out.append("void %s::registerBinding(lua_State* L)" % plan.binding)
        out.append("{")
        out.append("    static const luaL_Reg methods[] = {")
        for group in plan.groups.values():
            out.append("        { \"%s\", %s::%s }," % (group.lua_name, plan.binding, group.cpp_name))
        out.append("        { 0, 0 }")
        out.append("    };")
        out.append("")
        out.append('    pushGlobalTablePath(L, "%s");' % plan.lua_type)
        out.append("    luaL_register(L, NULL, methods);")
        for group in plan.static_groups.values():
            out.append('    registerStaticMethod(L, "%s", %s::%s);' % (group.lua_name, plan.binding, group.cpp_name))
        out.append("    lua_pop(L, 1);")
        out.append("}")

    def render_register(self, out):
        plan = self.plan
        config = self.config
        if plan.is_enum_struct:
            return self.render_enum_struct_register(out)
        out.append("void %s::registerBinding(lua_State* L)" % plan.binding)
        out.append("{")
        out.append("    static const luaL_Reg meta[] = {")
        if plan.owned:
            out.append("        { \"__gc\",       ownedObjectGc<%s> }," % self.receiver_type())
        elif not plan.is_table:
            out.append("        { \"__gc\",       noopGc },")
        out.append("        { \"__tostring\", %s::tostring }," % plan.binding)
        if plan.kind == "shared_ptr":
            out.append("        { \"__eq\",       %s_eq }," % plan.lua_name)
        for group in plan.groups.values():
            member = group.members[0]
            if member.metamethod:
                out.append("        { \"%s\", %s }," % (member.metamethod, self.meta_function_name(group)))
        out.append("        { 0, 0 }")
        out.append("    };")
        out.append("")
        out.append("    static const luaL_Reg methods[] = {")
        for group in plan.groups.values():
            out.append("        { \"%s\", %s::%s }," % (group.lua_name, plan.binding, group.cpp_name))
        out.append("        { 0, 0 }")
        out.append("    };")
        out.append("")
        index_fn = "%s_index" % plan.lua_name if plan.has_operator_index else "genericPropertyIndex"
        if plan.has_operator_index:
            newindex_fn = "%s_newindex" % plan.lua_name
        elif plan.is_table:
            newindex_fn = "tablePropertyNewIndex"
        else:
            newindex_fn = "genericPropertyNewIndex"
        out.append("    registerClass(")
        out.append("        L,")
        out.append("        %s::getMetatableName()," % plan.binding)
        out.append("        meta,")
        out.append("        methods,")
        out.append("        %s," % index_fn)
        out.append("        %s" % newindex_fn)
        out.append("    );")
        out.append("")
        out.append("    luaL_getmetatable(L, %s::getMetatableName());" % plan.binding)
        out.append("    lua_newtable(L);")
        for field in plan.fields:
            out.append('    registerGetter(L, "%s", %s_get_%s);' % (field.name, plan.lua_name, field.name))
        out.append('    lua_setfield(L, -2, "__getters");')
        out.append("")
        out.append("    lua_newtable(L);")
        for field in plan.fields:
            if field.setter:
                out.append('    registerSetter(L, "%s", %s_set_%s);' % (field.name, plan.lua_name, field.name))
        out.append('    lua_setfield(L, -2, "__setters");')
        for field, element in plan.fast_arrays:
            out.append("    " + fast_array_review_comment(self.env, element))
        if plan.parent:
            parent_binding = self.env.binding_of(plan.parent)
            where = "Register.cpp" if config.mode == "managed" else "RegisterBindings.cpp::registerInheritance()"
            out.append("")
            out.append("    // Inheritance (%s -> %s) is wired in %s" % (plan.lua_type, self.env.lua_type_of(plan.parent), where))
            if parent_binding:
                out.append("    // setMetatableParent(L, %s::getMetatableName(), %s);" % (plan.binding, parent_binding[2]))
        out.append("    lua_pop(L, 1);")
        has_class_table = bool(plan.static_groups or plan.ctor_group or plan.constants)
        if has_class_table:
            out.append("")
            if config.lua_table:
                out.append('    pushGlobalTablePath(L, "%s");' % plan.lua_type)
            else:
                out.append('    pushGlobalTable(L, "%s");' % plan.lua_type)
            for group in plan.static_groups.values():
                out.append('    registerStaticMethod(L, "%s", %s::%s);' % (group.lua_name, plan.binding, group.cpp_name))
            if plan.ctor_group:
                out.append("    registerConstructor(L, %s::construct);" % plan.binding)
            if plan.constants:
                if plan.ctor_group:
                    out.append("    lua_getmetatable(L, -1);")
                else:
                    out.append("    lua_newtable(L);")
                out.append("    lua_pushcfunction(L, %s_class_index);" % plan.lua_name)
                out.append('    lua_setfield(L, -2, "__index");')
                if plan.ctor_group:
                    out.append("    lua_pop(L, 1);")
                else:
                    out.append("    lua_setmetatable(L, -2);")
            if config.lua_table:
                out.append("    lua_pop(L, 1);")
            else:
                out.append('    lua_setglobal(L, "%s");' % plan.lua_type)
        out.append("}")

    # Layout checks (Kenshi)

    def render_layout_checks(self, out):
        plan = self.plan
        if self.config.layout_checks != "first_last":
            return
        own = [f for f in plan.record.get("fields", []) if not f.get("static") and f.get("offset") and f.get("access", "public") == "public"]
        if not own:
            return
        picks = [own[0]] if len(own) == 1 else [own[0], own[-1]]
        for field in picks:
            out.append('static_assert(offsetof(%s, %s) == %s, "%s::%s offset mismatch");' % (
                cpp03(plan.qualified), field["name"], field["offset"], plan.qualified, field["name"]))
        out.append("")

    # Whole files

    def render_header(self):
        plan = self.plan
        config = self.config
        w = Writer()
        w.line("#pragma once")
        w.extend(banner_lines(config, plan, self.models_dir, out_dir=self.out_dir))
        for prelude in config.prelude:
            w.line("#include %s" % prelude)
        w.line(config.include_line(plan.header))
        w.line()
        w.line("struct lua_State;")
        w.line()
        w.line("namespace KenshiLua")
        w.line("{")
        w.line("class %s" % plan.binding)
        w.line("{")
        w.line("public:")
        if not plan.is_enum_struct:
            w.line('    static const char* getMetatableName() { return "%s"; }' % plan.metatable)
        w.line("    static void registerBinding(lua_State* L);")
        if not plan.local_receiver and config.mode != "scaffold":
            w.line("    static %s* getInstance(lua_State* L, int idx);" % self.receiver_type())
        if plan.kind == "value" and Planner(self.env).converting_sources(plan.qualified):
            w.line("    static bool read(lua_State* L, int idx, %s& out);" % self.receiver_type())
        if not plan.is_enum_struct:
            w.line()
            w.line("    static int tostring(lua_State* L);")
        names = [g.cpp_name for g in plan.groups.values()] + [g.cpp_name for g in plan.static_groups.values()]
        if names:
            w.line()
        for name in names:
            w.line("    static int %s(lua_State* L);" % name)
        if plan.ctor_group:
            w.line("    static int construct(lua_State* L);")
        w.line("};")
        w.line("} // namespace KenshiLua")
        return cpp03(w.text())

    def render_cpp(self):
        plan = self.plan
        config = self.config
        env = self.env
        w = Writer()
        w.extend(banner_lines(config, plan, self.models_dir, out_dir=self.out_dir))
        w.line('#include "pch.h"')
        for prelude in config.prelude:
            w.line("#include %s" % prelude)
        w.line(config.include_line(plan.header))
        if self.exceptions and config.name == "Ogre":
            w.line(config.include_line("OgreException.h"))
        binding_header = "%s/%s.h" % (config.source_dir_relative[len("src/"):], plan.binding)
        w.line('#include "%s"' % binding_header)
        for include in sorted(plan.includes):
            w.line('#include "%s"' % include)
        hook_headers = sorted({spec["header"] for spec in config.polymorphic_push.values() if spec.get("header")})
        for header in hook_headers:
            if header not in plan.includes:
                w.line('#include "%s"' % header)
        w.line('#include "Lua/BindingHelpers.h"')
        w.line()
        w.line("namespace KenshiLua")
        w.line("{")
        w.line()
        body = []
        self.render_layout_checks(body)
        if plan.kind == "value":
            spec = config.values.get(plan.qualified, {})
            if spec.get("static_assert_size"):
                body.append('static_assert(sizeof(%s) == %d, "%s layout differs from the NDEBUG build");' % (
                    self.receiver_type(), spec["static_assert_size"], plan.qualified))
                body.append("")
        # 3. getInstance
        if plan.is_enum_struct:
            body.append("// structure: no getInstance (enum struct; the receiver is the integer value at index 1)")
            body.append("// structure: no metatable (enum struct; its functions sit on the constant table %s)" % plan.lua_type)
            body.append("")
        elif plan.is_table:
            body.append("// structure: no getInstance (table math type; the receiver is read into a stack temporary)")
            body.append("")
            self.render_table_helpers(body)
        else:
            if config.mode == "scaffold":
                body.append("static %s* getInstance(lua_State* L, int idx)" % self.receiver_type())
            else:
                body.append("%s* %s::getInstance(lua_State* L, int idx)" % (self.receiver_type(), plan.binding))
            body.append("{")
            hook = self.check_hook(plan.qualified) if plan.kind == "borrowed" else None
            if hook:
                body.append("    return %s(L, idx);" % hook)
            else:
                body.append("    return checkObject<%s>(L, idx, %s::getMetatableName());" % (self.receiver_type(), plan.binding))
            body.append("}")
            body.append("")
        if plan.kind == "value" and Planner(env).converting_sources(plan.qualified):
            self.render_value_read(body)
        # 4. getters and setters
        if plan.fields:
            body.append(SECTION_GETTERS)
            body.append("")
            self.render_field_accessors(body)
        # 5/6. methods and dispatch
        if plan.groups:
            body.append(SECTION_METHODS)
            body.append("")
            for group in plan.groups.values():
                self.render_group_function(group, body)
                self.render_reversed_meta(group, body)
        # 7. statics and constructors
        if plan.static_groups or plan.ctor_group or plan.constants:
            body.append(SECTION_STATICS)
            body.append("")
            for group in plan.static_groups.values():
                self.render_group_function(group, body)
            if plan.ctor_group:
                self.render_constructor(body)
            self.render_class_index(body)
        # 8. skip blocks
        self.render_skip_blocks(body)
        # 9. tostring and registration
        body.append(SECTION_REGISTRATION)
        body.append("")
        if plan.kind == "shared_ptr":
            self.render_shared_ptr_eq(body)
        if not plan.is_enum_struct:
            self.render_tostring(body)
        self.render_register(body)
        w.extend(body)
        w.line()
        w.line("} // namespace KenshiLua")
        return cpp03(w.text())

    def render_constructor(self, out):
        plan = self.plan
        group = plan.ctor_group
        base_index = 2
        if not group.multi:
            member = group.members[0]
            out.append(member.provenance())
            out.append("int %s::construct(lua_State* L)" % plan.binding)
            out.append("{")
            body = []
            if len(member.arities) > 1:
                body.append("int argc = lua_gettop(L) - 1;")
            inner = []
            self.arity_ladder(member, base_index, inner)
            self.wrap_exceptions(plan.lua_type, inner, body)
            out.extend("    " + text if text else "" for text in body)
            out.append("}")
            out.append("")
            return
        for member in group.members:
            out.append(member.provenance())
            out.append("static int %s(lua_State* L, int argc)" % member.helper)
            out.append("{")
            inner = []
            self.arity_ladder(member, base_index, inner)
            body = []
            self.wrap_exceptions(plan.lua_type, inner, body)
            if len(member.arities) == 1:
                body.insert(0, "(void)argc;")
            out.extend("    " + text if text else "" for text in body)
            out.append("}")
            out.append("")
        forms = [m.lua_signature() for m in group.members]
        out.append("// Overloads: %s." % join_and(forms))
        out.append("int %s::construct(lua_State* L)" % plan.binding)
        out.append("{")
        out.append("    int argc = lua_gettop(L) - 1;")
        for member in group.members:
            for arity in member.arities:
                condition = self.candidate_condition(member, arity, base_index, group)
                out.append("    if (%s) return %s(L, argc);" % (condition, member.helper))
        for member in group.members:
            for arity in member.arities:
                condition = self.relaxed_condition(member, arity, base_index, group)
                if condition:
                    out.append("    if (%s) return %s(L, argc);" % (condition, member.helper))
        out.append('    return luaL_error(L, "%s: no matching constructor; expected %s");' % (plan.lua_type, " or ".join(forms).replace('"', "'")))
        out.append("}")
        out.append("")


def join_and(items):
    if len(items) <= 1:
        return "".join(items)
    return ", ".join(items[:-1]) + " and " + items[-1]


def fast_array_spelling(spelling):
    """Ogre::FastArray<Character *> as written -> Ogre::FastArray<Character*>, without const or &."""
    text = re.sub(r"\bconst\b", "", spelling).replace("&", "")
    text = re.sub(r"\s*\*", "*", text)
    return re.sub(r"\s+", " ", text).strip()


def fast_array_review_comment(env, element):
    """Kenshi scaffold note for FastArray fields, as generate_class.py produced it."""
    element = fast_array_spelling(element)
    array_type = cpp03("Ogre::FastArray<%s>" % element)
    ref = TypeRef({"type": element, "canonical": element, "pointer": element.count("*"),
                   "base": element.replace("*", "").replace("const", "").strip() if not element.replace("*", "").strip() in ("float", "int", "bool", "double", "unsigned int", "std::string") else "",
                   "base_kind": "class"}, env)
    if element.endswith("*"):
        binding = env.binding_of(ref.base)
        meta = binding[2] if binding else "nullptr"
        wrapper = "OgreFastArrayPtrBinding<%s>" % element
    elif ref.base == "" or ref.category in ("integer", "number", "bool", "string", "special"):
        wrapper = "OgreFastArrayPrimitiveBinding<%s>" % element
        meta = "nullptr"
    else:
        binding = env.binding_of(ref.base)
        wrapper = "OgreFastArrayValueBinding<%s>" % element
        meta = binding[2] if binding else "nullptr"
    return '// Review src/Lua/Containers/RegisterArrays.cpp for %s, "%s", element %s.' % (wrapper, array_type, meta)


# ---------------------------------------------------------------------------
# Library-level driving


class EmitResult:
    def __init__(self):
        self.written = []
        self.unchanged = []
        self.deleted = []
        self.notes = []
        self.files = {}


def build_environment(config, model, project_root=PROJECT_ROOT):
    from . import registry as registry_module
    namespaces = {}
    try:
        for library in registry_module.discover(project_root):
            if library.lua_table:
                namespaces[library.lua_table] = library.namespace or library.lua_table
    except BindgenError:
        pass
    known = discover_known_bindings(project_root, namespaces)
    return Environment(config, model, project_root, known)


def plan_library(env, classes=None):
    """Plans for the requested classes (qualified or Lua names) or every configured class."""
    planner = Planner(env)
    config = env.config
    plans = []
    if classes is None:
        for rule in config.classes:
            if rule.name == env.shared_ptr_template or rule.legacy:
                continue
            plans.append(planner.plan_class(rule.name))
        for typedef in config.shared_ptr:
            plans.append(planner.plan_shared_ptr(typedef))
        if not config.classes:
            for qualified in sorted(env.model["classes"]):
                plans.append(planner.plan_class(qualified))
        return plans
    from .model import find_class
    for name in classes:
        shared = next((t for t, spec in config.shared_ptr.items() if spec["lua"] == name or t == name), None)
        if shared:
            plans.append(planner.plan_shared_ptr(shared))
            continue
        # Configured classes first: a template instance is named by its qualified spelling or Lua name.
        qualified = next((rule.name for rule in config.classes
                          if name in (rule.name, config.class_lua_name(rule.name))), None)
        if qualified is None:
            qualified = find_class(env.model, name, config.namespace)
        if config.mode == "managed" and qualified not in env.library_classes:
            raise EmitError("class %s is not in the %s allowlist (binding.toml [[classes]])" % (qualified, config.name))
        rule = config.class_rules.get(qualified)
        if rule is not None and rule.legacy:
            raise EmitError("class %s is still hand-written (legacy = true in binding.toml)" % qualified)
        plans.append(planner.plan_class(qualified))
    return plans


def check_binding_names(env, plans):
    """A binding class or file stem must be unique across libraries: the classes share the
    KenshiLua namespace and the object files share one intermediate directory."""
    own_dir = env.config.source_dir_relative[len("src/"):]
    for plan in plans:
        for known in env.known.values():
            if known.binding == plan.binding and not known.header.startswith(own_dir + "/"):
                raise EmitError("%s for %s collides with %s; set binding = \"%s%s\" on its [[classes]] entry"
                                % (plan.binding, plan.qualified, known.header, env.config.name, plan.binding))


def render_files(env, plans, models_dir=MODELS_DIR, out_dir=None):
    check_binding_names(env, plans)
    files = {}
    for plan in plans:
        renderer = Renderer(env, plan, models_dir, out_dir)
        files[plan.binding + ".h"] = renderer.render_header()
        files[plan.binding + ".cpp"] = renderer.render_cpp()
    return files


def emit_library(config, model, project_root=PROJECT_ROOT, classes=None, all_classes=False, out_dir=None,
                 models_dir=MODELS_DIR, update_project=False):
    from . import register as register_module
    from . import project as project_module

    env = build_environment(config, model, project_root)
    plans = plan_library(env, None if all_classes else classes)
    result = EmitResult()
    if out_dir is None:
        out_dir = (pathlib.Path(project_root) / config.scaffold_dir) if config.mode == "scaffold" else config.source_dir
    out_dir = pathlib.Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    files = render_files(env, plans, models_dir, None if out_dir == config.source_dir else out_dir)
    if all_classes and config.mode == "managed":
        files.update(register_module.render_register(env, plans, models_dir))
        if config.generate_enums:
            files.update(register_module.render_enum_files(env, models_dir))
    for name, text in sorted(files.items()):
        path = out_dir / name
        if config.mode == "scaffold" and path.exists() and out_dir == config.source_dir:
            result.notes.append("left existing %s untouched" % path)
            continue
        # Unchanged files keep their timestamp so a re-emit does not recompile the whole library.
        if path.exists() and path.read_text(encoding="utf-8") == text:
            result.unchanged.append(path)
            continue
        path.write_text(text, encoding="utf-8", newline="\n")
        result.written.append(path)
    result.files = files
    for plan in plans:
        for note in plan.notes:
            result.notes.append("%s: %s" % (plan.lua_name, note))
    if all_classes and config.mode == "managed" and out_dir == config.source_dir:
        expected = set(files)
        for path in sorted(config.source_dir.glob("*Binding.cpp")) + sorted(config.source_dir.glob("*Binding.h")):
            if path.name.endswith(".manual.cpp"):
                continue
            if path.name not in expected and is_managed_file(path):
                path.unlink()
                result.deleted.append(path)
        if update_project:
            # A hand-written <Class>Binding.manual.cpp companion compiles with its generated file.
            expected |= {plan.binding + ".manual.cpp" for plan in plans if plan.manual}
            changed = project_module.sync_project_items(pathlib.Path(project_root), config, expected)
            result.notes.extend(changed)
    return result


def is_managed_file(path):
    try:
        head = path.read_text(encoding="utf-8", errors="ignore")[:400]
    except OSError:
        return False
    return "GENERATED FILE - do not edit" in head


def check_library(config, model, project_root=PROJECT_ROOT, models_dir=MODELS_DIR):
    """Compare a fresh in-memory emit with the files in the library source dir."""
    from . import register as register_module
    from . import project as project_module

    env = build_environment(config, model, project_root)
    plans = plan_library(env, None)
    files = render_files(env, plans, models_dir, None)
    files.update(register_module.render_register(env, plans, models_dir))
    if config.generate_enums:
        files.update(register_module.render_enum_files(env, models_dir))
    problems = []
    for name, text in sorted(files.items()):
        path = config.source_dir / name
        if not path.is_file():
            problems.append("missing generated file %s" % path.relative_to(project_root).as_posix())
            continue
        if path.read_text(encoding="utf-8") != text:
            problems.append("%s differs from a fresh emit" % path.relative_to(project_root).as_posix())
    for path in sorted(config.source_dir.glob("*.cpp")) + sorted(config.source_dir.glob("*.h")):
        if path.name not in files and is_managed_file(path):
            problems.append("%s is generated but no longer produced; delete it or restore its class" % path.relative_to(project_root).as_posix())
    companions = {plan.binding + ".manual.cpp" for plan in plans if plan.manual}
    problems.extend(project_module.missing_project_items(pathlib.Path(project_root), config, set(files) | companions))
    return problems
