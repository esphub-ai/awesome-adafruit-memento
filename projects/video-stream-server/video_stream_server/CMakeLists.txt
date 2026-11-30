if(CMAKE_BUILD_EARLY_EXPANSION)
    idf_component_register(REQUIRES esp_http_server)
    return()
endif()

include(FetchContent)

find_package(Git REQUIRED)
FetchContent_Declare(video_stream_upstream
    URL https://codeload.github.com/espressif/esp-iot-solution/tar.gz/4a569c9a49e9aecc548a396da71fbde560243a5a
    URL_HASH SHA256=383d85a3cfe9c5bc7746526b81733a2786c7b8de4525d331c722c01c1df9322b
    PATCH_COMMAND "${GIT_EXECUTABLE}" apply --no-index "${CMAKE_CURRENT_LIST_DIR}/../esphub.patch")
FetchContent_GetProperties(video_stream_upstream)
if(NOT video_stream_upstream_POPULATED)
    FetchContent_Populate(video_stream_upstream)
endif()

set(upstream_main "${video_stream_upstream_SOURCE_DIR}/examples/camera/video_stream_server/main")
idf_component_register(
    SRCS "${upstream_main}/take_picture.c" "${upstream_main}/stram_server.c"
    PRIV_INCLUDE_DIRS "${video_stream_upstream_SOURCE_DIR}/examples/common_components/camera/include"
    REQUIRES esp_http_server
)
