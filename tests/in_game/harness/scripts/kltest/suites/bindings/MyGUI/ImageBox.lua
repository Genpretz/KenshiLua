local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.ImageBox, generated from MyGUI's C++ API (OgreBindingsPlan.md step 5).
-- Every widget a case creates is destroyed in the same case.
local function create(name)
    return assert(MyGUI.Gui.getInstance():createWidgetT("ImageBox", "ImageBox", 0, 0, 64, 64,
        MyGUI.Align.Default, "Window", name)) --[[@as MyGUI.ImageBox]]
end

runner.register_menu_suite("bindings/MyGUI/ImageBox/cases", function(ctx)
    ctx.test("MyGUI.ImageBox.setItemResource: a Kenshi image set and its frames", function(t)
        local image = create("kltest_imagebox_resource")
        local ok, err = pcall(function()
            t.assert_true(MyGUI.ResourceManager.getInstance():isExist("Kenshi_MiscImages"), "resource exists")
            t.assert_true(image:setItemResource("Kenshi_MiscImages"), "setItemResource reports success")
            image:setImageTile(MyGUI.IntSize(16, 16))
            image:setImageCoord(MyGUI.IntCoord(0, 0, 16, 16))
            t.assert_equal(image:getTypeName(), "ImageBox", "getTypeName")
        end)
        MyGUI.Gui.getInstance():destroyWidget(image)
        t.assert_true(ok, tostring(err))
    end)

    ctx.test("MyGUI.ImageBox.setImageTile: the deprecated integer forms and setImageResource still work", function(t)
        ---@diagnostic disable: param-type-mismatch, redundant-parameter, undefined-field, missing-parameter, missing-fields -- deprecated forms are left out of the definitions
        local image = create("kltest_imagebox_old")
        local ok, err = pcall(function()
            image:setImageTile(16, 16)
            image:setImageCoord(0, 0, 16, 16)
            image:setImageCoord({ left = 0, top = 0, width = 8, height = 8 })
            image:setImageResource("Kenshi_MiscImages")
            t.assert_true(not pcall(image.setImageTile, image, "sixteen"), "a string that is not a number is still rejected")
        end)
        MyGUI.Gui.getInstance():destroyWidget(image)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: param-type-mismatch, redundant-parameter, undefined-field, missing-parameter, missing-fields
    end)

    ctx.test("MyGUI.ImageBox.setImageRect: the old argument forms still work", function(t)
        ---@diagnostic disable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch -- deprecated argument forms
        local image = create("kltest_imagebox_argument_forms")
        local ok, err = pcall(function()
            image:setImageInfo("Kenshi_MiscImages", 0, 0, 16, 16, 16, 16)
            image:setImageRect(0, 0, 8, 8)
            image:setImageTile()
        end)
        MyGUI.Gui.getInstance():destroyWidget(image)
        t.assert_true(ok, tostring(err))
        ---@diagnostic enable: param-type-mismatch, missing-parameter, redundant-parameter, missing-fields, assign-type-mismatch
    end)
end, { exclude_from = { "smoke" } })
