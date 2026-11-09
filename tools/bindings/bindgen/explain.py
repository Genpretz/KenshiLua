"""``generate.py explain``: each member's decision, reason, link evidence and near misses."""

from . import PROJECT_ROOT
from .emitter import build_environment, plan_library


def format_link(record):
    link = record.get("link", {})
    status = link.get("status", "unknown")
    evidence = link.get("evidence", {})
    parts = [status]
    if record.get("mangled"):
        parts.append("mangled " + record["mangled"])
    if evidence.get("source"):
        parts.append("via " + evidence["source"])
    if evidence.get("rva") or record.get("rva"):
        parts.append("RVA " + str(evidence.get("rva") or record.get("rva")))
    if evidence.get("reason"):
        parts.append(evidence["reason"])
    text = ", ".join(parts)
    misses = evidence.get("near_misses") or []
    if misses:
        shown = ["%s (%s)" % (m.get("export"), m.get("access") or "?") for m in misses]
        more = evidence.get("near_miss_count", len(misses)) - len(misses)
        text += "\n      near misses: " + "; ".join(shown)
        if more > 0:
            text += "; +%d more" % more
    return text


def explain_class(config, model, project_root=PROJECT_ROOT, class_name=None, method=None):
    env = build_environment(config, model, project_root)
    plan = plan_library(env, [class_name])[0]
    lines = []
    lines.append("%s (%s) -> %s, kind %s, file %s.cpp" % (plan.qualified, plan.header, plan.metatable, plan.kind, plan.binding))
    if plan.parent:
        lines.append("parent: %s" % plan.parent)
    if plan.manual:
        lines.append("companion: %s.manual.cpp (registerManual_%s)" % (plan.binding, plan.lua_name))
    for note in plan.notes:
        lines.append("note: %s" % note)

    def wanted(name, lua_name=""):
        return method is None or name == method or lua_name == method

    members = list(plan.bound_members()) + plan.skipped_members
    members.sort(key=lambda m: (m.line, m.name))
    for member in members:
        if not wanted(member.name, member.lua_name):
            continue
        lines.append("")
        lines.append("%s  [%s:%d]" % (member.signature(), member.header, member.line))
        if member.status == "bound":
            where = {"method": "methods[]", "static": "class table", "ctor": "constructor"}[member.kind]
            arities = ", ".join(str(a) for a in member.arities) or "n/a"
            lines.append("  bound as %s (%s), arities %s%s" % (member.lua_name, where, arities,
                                                             ", metamethod " + member.metamethod if member.metamethod else ""))
            for arity, reason in member.dropped:
                lines.append("  arity %d dropped: %s" % (arity, reason))
        else:
            lines.append("  skipped: %s" % member.reason)
        if member.flattened:
            lines.append("  flattened from %s" % member.declared_in)
        lines.append("  link: " + format_link(member.record))
    for field in plan.fields + plan.constants + plan.skipped_fields:
        if not wanted(field.name):
            continue
        lines.append("")
        lines.append("%s::%s (%s)  [%s:%d]" % (field.declared_in, field.name, field.record.get("type", "?"), plan.header, field.line))
        if field.reason:
            lines.append("  skipped: %s" % field.reason)
        elif field.constant:
            lines.append("  bound as class-table constant")
            lines.append("  link: " + format_link(field.record))
        else:
            access = "getter and setter" if field.setter else "getter"
            lines.append("  bound as property (%s)" % access)
    if plan.skipped_members or plan.skipped_fields:
        reasons = {}
        for member in plan.skipped_members:
            key = member.reason.split(":")[0].split(" (")[0]
            reasons[key] = reasons.get(key, 0) + 1
        for field in plan.skipped_fields:
            key = field.reason.split(":")[0].split(" (")[0]
            reasons[key] = reasons.get(key, 0) + 1
        lines.append("")
        lines.append("skip summary: " + ", ".join("%s x%d" % (k, v) for k, v in sorted(reasons.items())))
    return "\n".join(lines)
