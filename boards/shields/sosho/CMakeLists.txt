# SO-SHO shield-local sources.
#
# ZMK loads a shield's CMakeLists.txt when the shield is selected. Keeping
# these sources here makes the custom input processors and Studio behaviors
# part of both local west builds and the reusable GitHub build workflow; a
# standalone CMakeLists.txt at the repository root is not consumed by ZMK's
# application build.
set(SOSHO_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/src")

target_sources(app PRIVATE
  "${SOSHO_SOURCE_DIR}/boot_delay_hack.c"
  "${SOSHO_SOURCE_DIR}/sosho_axis_lock.c"
  "${SOSHO_SOURCE_DIR}/sosho_runtime_scale.c"
  "${SOSHO_SOURCE_DIR}/sosho_encoder_runtime.c"
  "${SOSHO_SOURCE_DIR}/sosho_behavior_encoder.c"
)

if (CONFIG_SETTINGS)
  target_sources(app PRIVATE "${SOSHO_SOURCE_DIR}/sosho_sleep_runtime.c")
endif()

if (NOT CONFIG_ZMK_SPLIT OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
  target_sources(app PRIVATE
    "${SOSHO_SOURCE_DIR}/sosho_scroll_inertia.c"
    "${SOSHO_SOURCE_DIR}/sosho_macro_runtime.c"
    "${SOSHO_SOURCE_DIR}/sosho_macro_rpc.c"
    "${SOSHO_SOURCE_DIR}/sosho_sleep_rpc.c"
    "${SOSHO_SOURCE_DIR}/sosho_encoder_rpc.c"
    "${SOSHO_SOURCE_DIR}/sosho_behavior_controls.c"
    "${SOSHO_SOURCE_DIR}/sosho_behavior_macro.c"
    "${SOSHO_SOURCE_DIR}/sosho_tap_dance.c"
  )
endif()

target_sources_ifdef(CONFIG_DT_HAS_SOSHO_INPUT_CIRCULAR_SCROLL_ENABLED app PRIVATE
  "${SOSHO_SOURCE_DIR}/sosho_circular_scroll_core.c"
  "${SOSHO_SOURCE_DIR}/sosho_circular_scroll.c"
)
