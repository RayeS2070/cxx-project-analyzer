# -----------------------------------

add_subdirectory(render)
add_subdirectory(components)

target_sources(${CXXA_MODULE} PRIVATE
        widget_system.cpp
        widget.cpp
)
