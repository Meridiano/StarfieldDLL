-- xmake requirement
set_xmakever("3.0.0")

-- include subprojects
includes("lib/commonlibsf")

-- set project constants
set_project("DialogueEdgeMovement")
set_version("1.1.0")
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")

-- add common rules
add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")

-- set optionals
set_config("commonlib_ini", true)
set_policy("package.requires_lock", true)
set_defaultmode("releasedbg")

-- define targets
target("DialogueEdgeMovement")
    add_rules("commonlibsf.plugin", {
        name = "DialogueEdgeMovement",
        author = "Meridiano",
        description = "Dialogue Edge Movement SFSE DLL",
        email = "discord:@meridiano",
        options = {
            address_library = true,
            no_struct_use = true
        }
    })

    -- add src files
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
    set_pcxxheader("src/pch.h")
