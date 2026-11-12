local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ScrollView, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("ScrollView", "Kenshi_ScrollView", 0, 0, 120, 120,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.ScrollView]]
end

runner.register_menu_suite("bindings/MyGUI/ScrollView/cases", function(ctx)
    ctx.test("MyGUI.ScrollView.getViewCoord: canvas and view values are MyGUI values, as in C++", function(t)
        local view = create("kltest_scrollview_values")
        local ok, err = pcall(function()
            view:setCanvasSize(MyGUI.IntSize(400, 300))
            t.assert_equal(view:getCanvasSize().width, 400, "setCanvasSize(IntSize)")
            view:setCanvasSize(500, 350)
            t.assert_equal(view:getCanvasSize().height, 350, "setCanvasSize(width, height)")
            view:setViewOffset(MyGUI.IntPoint(0, -10))
            t.assert_match(tostring(view:getViewOffset()), "MyGUI.IntPoint", "getViewOffset")
            t.assert_match(tostring(view:getViewCoord()), "MyGUI.IntCoord", "getViewCoord")
            t.assert_true(view:getViewCoord().width > 0, "view width")
        end)
        MyGUI.Gui.getInstance():destroyWidget(view)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.ScrollView.setViewOffset: the deprecated integer and table forms still work", function(t)
        ---@diagnostic disable: param-type-mismatch, redundant-parameter, missing-fields -- deprecated forms are left out of the definitions
        local view = create("kltest_scrollview_old")
        local ok, err = pcall(function()
            view:setCanvasSize(MyGUI.IntSize(400, 300))
            view:setViewOffset(0, -20)
            local integers = view:getViewOffset().top
            view:setViewOffset({ left = 0, top = -30 })
            local tableForm = view:getViewOffset().top
            view:setViewOffset(MyGUI.IntPoint(0, -20))
            t.assert_equal(integers, view:getViewOffset().top, "setViewOffset(left, top) matches the C++ form")
            t.assert_true(tableForm ~= nil, "table form accepted")
        end)
        MyGUI.Gui.getInstance():destroyWidget(view)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: param-type-mismatch, redundant-parameter, missing-fields
    end)
end, { exclude_from = { "smoke" } })
