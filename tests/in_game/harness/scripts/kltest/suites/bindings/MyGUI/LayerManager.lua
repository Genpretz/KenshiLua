local runner = require("kltest.runner")

-- Hand-written cases for MyGUI.LayerManager and its layers, generated from MyGUI's C++ API
-- (OgreBindingsPlan.md step 5). The cases read the game's layers and change nothing.
runner.register_menu_suite("bindings/MyGUI/LayerManager/cases", function(ctx)
    ctx.test("MyGUI.LayerManager.getLayer: layers by index and by name", function(t)
        local layers = MyGUI.LayerManager.getInstance()
        t.assert_equal(MyGUI.LayerManager.getClassTypeName(), "LayerManager", "singleton class name")
        t.assert_true(layers:getLayerCount() > 0, "the game has layers")
        local first = assert(layers:getLayer(0), "the first layer")
        t.assert_true(layers:isExist(first:getName()), "isExist finds the first layer's name")
        t.assert_equal(assert(layers:getByName(first:getName())):getName(), first:getName(), "getByName")
        t.assert_nil(layers:getByName("kltest_no_such_layer", false), "nil with throw false")
        t.assert_true(not pcall(layers.getByName, layers, "kltest_no_such_layer"), "an error with the default throw")
        t.assert_match(tostring(first:getSize()), "MyGUI.IntSize", "ILayer:getSize")
    end)

    ctx.test("MyGUI.LayerManager.getEnumerator: next and current walk the layers", function(t)
        local layers = MyGUI.LayerManager.getInstance()
        local count = 0
        local enumerator = layers:getEnumerator()
        while enumerator:next() do
            t.assert_equal(type(enumerator:current():getName()), "string", "each layer has a name")
            count = count + 1
        end
        t.assert_equal(count, layers:getLayerCount(), "one step per layer")
    end)
end, { exclude_from = { "smoke" } })
