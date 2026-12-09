set_project("lydia")
set_version("0.1.0")
set_languages("c++23")

set_warnings("all", "extra")

add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate")

set_allowedplats("windows", "mingw")

add_requires("abseil")

target("lydia")
  set_kind("binary")
  add_packages("abseil")

  add_defines("UNICODE", "_UNICODE")

  add_files("src/**.cc")
  add_headerfiles("src/**.h")
  add_includedirs("src")

  if is_mode("release") then
    set_policy("build.optimization.lto", true)
  end

  if is_plat("mingw") then
    add_syslinks("pthread")
  end

  add_ldflags("-static")