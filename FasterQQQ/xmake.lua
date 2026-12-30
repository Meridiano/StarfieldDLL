-- xmake requirement
set_xmakever("3.0.0")

-- new safetyhook
package("safetyhook_27DEC2026")
    set_base("safetyhook")
    add_versions("v0.9.0", "e2aa11232745eb640f62cc93cd89a35aa6ed5dbc1ec281b8cebfe0b0dc0f66bc")
package_end()

-- add requirements
includes("lib/commonlibsf")
add_requires("safetyhook_27DEC2026")

-- set project constants
set_project("FasterQQQ")
set_version("1.0.0")
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")

-- add common rules
add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")

-- set optionals
set_policy("package.requires_lock", true)
set_defaultmode("releasedbg")

-- define targets
target("FasterQQQ")
    add_packages("safetyhook_27DEC2026")
    add_rules("commonlibsf.plugin", {
        name = "FasterQQQ",
        author = "Meridiano",
        description = "Add process termination to QQQ",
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
