# Emerald

Some various utilities I use in some of my mods.

I highly recommend pinning to a specific commit because I like to change things a lot

## CMake Options

All of these can be toggled with `set(OPTION_NAME VALUE)` \
For example, `set(EMERALD_SKIP_ALL ON)`

`EMERALD_SKIP_ALL`: If Emerald should skip building everything included in the library. \
`EMERALD_SKIP_ACTIONS`: If Emerald should skip building the actions included in the library. \
`EMERALD_SKIP_NODES`: If Emerald should skip building the nodes included in the library. \
`EMERALD_SKIP_UTILS`: If Emerald should skip building the utilities included in the library. Note that some are header only, so this won't apply to those. \
`EMERALD_BUILD_TESTS`: If Emerald should build the test mod.

If you want properties in DevTools, add `EMERALD_DEVTOOLS` to Emerald's compile definitions. \
I don't recommend shipping your mod with this. Use it only for debug. \
It could cause issues if other mods use different versions of the library.

## Classes and methods

### Actions

`SizeTo`: Changes the content size of the node over time. \
This will probably be more useful with NineSlice than anything.

`TextTo`: Changes the text of the node over time. \
Supports nodes that inherit CCLabelProtocol (this includes geode::Label!)

### Make

Make is just my version of UIBuilder basically. \
Currently supports many cocos nodes, most geode nodes, some gd nodes, and AUP nodes.

### Nodes

`DragButton`: A class inheriting geode::Button that is draggable.

`MiniLayer`: A popup that wraps another class and drops down over the screen. Pass in the layer and its back button. \
Designed to look similar to how opening the shop looks.

`PagedPopup`: A popup that has pages. Who would have thought?

`ThanksPopup`: A popup designed for showing special thanks for a mod or similar. More for personal use than anything.
- With this, there's also an icon cache class. Keep in mind I might move this to its own header later.

`Styling`: Technically not a node but who cares. Just some stuff used for styling.

### Utilities

`Intercepter`: A CCMenuItem callback replacer designed to act kind of like a hook for CCMenuItems, in a way. \
Stores itself in a CCArray user object, and should theoretically work with other interceptors. Based somewhat on CCMenuItemExt's implementation. \
Yes there is a typo in the class name, but I really don't feel like fixing it.

`NodeQuery`: A more convenient way to chain getting nodes. \
Includes id, id recursive, index, tag, type, sprite, and sprite frame.

`getSettingFast`: Caches the value of a setting and listens for changes, since getSettingValue can be slow if used a lot repeatedly. \
Not entirely sure who originally made it, it's been floating around geode for a while.

`_gode`: Like _spr but always geode.loader

`_emrld`: Like _spr but always km7dev.emerald, More for internal use

`addModIdOperator`: Adds an operator like _spr, _gode, and _emrld.

## Other dependencies

Some stuff is supported via dependencies.
- Make supports nodes from Alpha's UI Pack. May also support cue in the future, idk tho.

## Special Thanks

- [camila](https://github.com/camila314) - Created UIBuilder, which this library's Make is heavily based on.
- [dankmeme01](https://github.com/dankmeme01) - Showing how to make a rate limiter for requests