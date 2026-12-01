add_rules("mode.debug", "mode.release")

add_repositories("liteldev-repo https://github.com/LiteLDev/xmake-repo.git")
add_repositories("groupmountain-repo https://github.com/GroupMountain/xmake-repo.git")

if not has_config("vs_runtime") then
    set_runtimes("MD")
end
set_toolchains("clang-cl")
add_requires("levilamina 26.60.5", {configs = {target_type = "server"}})
add_requires("legacyremotecall")
add_requires("levibuildscript 0.6.1")
add_requires("ilistenattentively 0.18.0")
add_requires("gmlib 26.60.0")
-- ModAPI 还没有 26.60 的 xmake 包（xmake-repo 最高 26.51.0，Release 也无 26.60 tag），
-- 而 26.51 的 SDK 头文件在 BDS 26.60 的 mc 头下编不过（ICustomItem override 报错），
-- 所以这里用 thirdparty 里的 ModAPI 26.60 预编译 SDK。
-- 对应 ModAPI 分支 feat/26.60-native-blocks，commit 70720819。
add_requires("zstr 1.0.8", "minizip-ng 4.0.9")

target("GMLIB-LegacyRemoteCallApi")
    add_cxflags(
        "/utf-8",
        "/bigobj"
    )
    add_defines(
        "NOMINMAX",
        "UNICODE",
        "_HAS_CXX23=1"
    )
    add_defines("LL_PLAT_S")  --TODO: check client compatibility
    add_files(
        "src/**.cpp"
    )
    add_packages(
        "levilamina",
        "legacyremotecall",
        "levibuildscript",
        "ilistenattentively",
        "zstr",
        "minizip-ng",
        "gmlib"
    )
    add_includedirs("thirdparty/modapi/include")
    add_linkdirs("thirdparty/modapi/lib")
    add_links("ModAPI")
    add_rules("@levibuildscript/linkrule")
    add_rules("@levibuildscript/modpacker")
    set_exceptions("cxx")
    set_kind("shared")
    set_languages("cxx20")
    set_symbols("debug")
    after_build(function (target)
        local target_path = path.join("bin", target:name(), "lib")
        if os.exists(target_path) then 
            os.rm(target_path)
        end
        os.cp("lib", target_path)
    end)
