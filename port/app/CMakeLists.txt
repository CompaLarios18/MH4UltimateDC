# mh4u: the port's own app (main.cpp). A window of its own (SDL2) around Azahar's core with the
# game's recompiled code as the CPU. Built with port/ when Azahar is configured with SDL2.

# Dear ImGui (MIT, third_party/imgui/LICENSE.txt), v1.92.9b, for the app's menus: the core and
# the SDL2 platform backend here; each renderer's backend is added where it is used.
set(MH4U_IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui")
add_library(mh4u_imgui STATIC
    ${MH4U_IMGUI_DIR}/imgui.cpp
    ${MH4U_IMGUI_DIR}/imgui_draw.cpp
    ${MH4U_IMGUI_DIR}/imgui_tables.cpp
    ${MH4U_IMGUI_DIR}/imgui_widgets.cpp
    ${MH4U_IMGUI_DIR}/backends/imgui_impl_sdl2.cpp
)
target_include_directories(mh4u_imgui PUBLIC ${MH4U_IMGUI_DIR} ${MH4U_IMGUI_DIR}/backends)
target_link_libraries(mh4u_imgui PUBLIC SDL2::SDL2)
target_compile_definitions(mh4u_imgui PUBLIC IMGUI_DISABLE_OBSOLETE_FUNCTIONS SDL_MAIN_HANDLED)

add_executable(mh4u
    config.cpp
    config.h
    dialog.cpp
    dialog.h
    icon.cpp
    icon.h
    input.cpp
    input.h
    invite.cpp
    invite.h
    main.cpp
    # rooms on this network, found with no address typed
    lan.cpp
    lan.h
    # the network room: join, host, leave, before the game and while it runs
    multiplayer.cpp
    multiplayer.h
    # pause and fast forward, playing alone
    speed.cpp
    speed.h
    # what the player is told when the game doesn't start or stops with an error
    stop_message.cpp
    stop_message.h
    # the keyboard-and-mouse mode's arithmetic (the mouse as the camera, the item bar's scroll)
    kbm.cpp
    kbm.h
    # touch taps: keys that touch the touch screen at a point, and their one-key-one-input rule
    taps.cpp
    taps.h
    window.cpp
    window.h
    # the in-game menu (Dear ImGui over the game) and the 3DS software keyboard
    ui/fps_counter.cpp
    ui/fps_counter.h
    ui/crosshair.cpp
    ui/crosshair.h
    ui/hint.cpp
    ui/hint.h
    ui/key_guides.cpp
    ui/key_guides.h
    ui/keyboard.cpp
    ui/keyboard.h
    ui/layer.h
    ui/menu.cpp
    ui/menu.h
    ui/menu_editor.cpp
    ui/menu_keys.cpp
    ui/menu_pages.cpp
    ui/menu_parts.h
    ui/menu_rules.cpp
    ui/menu_rules.h
    ui/menu_search.cpp
    ui/multiplayer_tab.cpp
    ui/multiplayer_tab.h
    ui/nav.cpp
    ui/nav.h
    ui/options.cpp
    ui/options.h
    ui/settings_index.cpp
    ui/settings_index.h
    ui/touch_taps.cpp
    ui/touch_taps.h
    ui/ui.cpp
    ui/ui.h
)
target_include_directories(mh4u PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
# each renderer's window, with Dear ImGui's backend for it (compiled in ui/render_*.cpp)
if (ENABLE_OPENGL)
    target_sources(mh4u PRIVATE window_gl.cpp ui/render_gl.cpp)
    target_link_libraries(mh4u PRIVATE glad)
endif()
if (ENABLE_VULKAN)
    target_sources(mh4u PRIVATE window_vk.cpp ui/render_vk.cpp)
    target_link_libraries(mh4u PRIVATE vulkan-headers)
endif()
if (ENABLE_SOFTWARE_RENDERER)
    target_sources(mh4u PRIVATE window_sw.cpp ui/render_sw.cpp)
endif()

# The launcher (launcher/): the home screen before the game, in a window of its own drawn with
# an SDL_Renderer and Dear ImGui (its SDL_Renderer backend), so it needs none of Azahar's
# renderers. It lists a lobby's rooms with httplib and reads the tools' JSON with nlohmann's.
target_sources(mh4u PRIVATE
    # the launcher's own file browser, beside the system's file dialogs (pick)
    launcher/browse.cpp
    launcher/browse.h
    launcher/checks.cpp
    launcher/checks.h
    # the environment of the programs it starts, without the AppImage's additions (Linux)
    launcher/environment.cpp
    launcher/environment.h
    launcher/game_file.cpp
    launcher/game_file.h
    launcher/launcher.cpp
    launcher/launcher.h
    launcher/lobby.cpp
    launcher/lobby.h
    launcher/paths.cpp
    launcher/paths.h
    launcher/pick.cpp
    launcher/pick.h
    launcher/process.cpp
    launcher/process.h
    launcher/screen_home.cpp
    launcher/screen_mods.cpp
    launcher/screen_online.cpp
    launcher/screen_settings.cpp
    launcher/screen_setup.cpp
    launcher/state.h
    launcher/tools.cpp
    launcher/tools.h
    launcher/ui.cpp
    launcher/ui.h
    # the update by its code when its version label isn't v1.3.0's (no Azahar: tested on its own)
    launcher/update_code.cpp
    launcher/update_code.h
    launcher/updater.cpp
    ${MH4U_IMGUI_DIR}/backends/imgui_impl_sdlrenderer2.cpp
)
target_include_directories(mh4u PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(mh4u PRIVATE mh4u_imgui httplib json-headers)
# the port's commit on the home screen, and the repository's tools/ for a build from source
# (a package carries them in mh4u-tools/)
execute_process(COMMAND git rev-parse --short HEAD WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                OUTPUT_VARIABLE MH4U_PORT_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
set_source_files_properties(launcher/launcher.cpp launcher/updater.cpp PROPERTIES
                            COMPILE_DEFINITIONS "MH4U_PORT_COMMIT=\"${MH4U_PORT_COMMIT}\"")
set_source_files_properties(launcher/tools.cpp PROPERTIES
                            COMPILE_DEFINITIONS "MH4U_SOURCE_TOOLS_DIR=\"${MH4U_TOOLS_DIR}\"")
if (WIN32)
    # httplib's TLS (the system's certificates), the folder picker (COM), the PC's addresses
    target_link_libraries(mh4u PRIVATE crypt32 ole32 uuid ws2_32)
endif()

target_compile_definitions(mh4u PRIVATE SDL_MAIN_HANDLED)
target_link_libraries(mh4u PRIVATE mh4u_backend mh4u_imgui audio_core citra_common citra_core
                      input_common network video_core inih SDL2::SDL2 ${PLATFORM_LIBRARIES}
                      Threads::Threads)
if (ENABLE_WEB_SERVICE)
    target_link_libraries(mh4u PRIVATE web_service)
endif()

if (WIN32)
    # a game's window, no console window behind it
    set_target_properties(mh4u PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_libraries(mh4u PRIVATE comdlg32 shell32)
    # the executable's icon and version information (icon/mh4u.rc, compiled by windres)
    enable_language(RC)
    target_sources(mh4u PRIVATE icon/mh4u.rc)
endif()
if (APPLE)
    # Vulkan runs on MoltenVK, which Azahar's build fetches (MOLTENVK_LIBRARY); the package puts
    # it next to the executable
    set_target_properties(mh4u PROPERTIES BUILD_RPATH "@executable_path"
                          INSTALL_RPATH "@executable_path;@executable_path/../Frameworks")
endif()
