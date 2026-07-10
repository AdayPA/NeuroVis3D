# SPDX-License-Identifier: MIT
#
# NeuroVis3D keeps this small bootstrap in-tree and downloads the pinned
# CPM.cmake release into the build directory during configure.

set(NEUROVIS_CPM_VERSION "0.42.3")
set(NEUROVIS_CPM_FILE "${CMAKE_BINARY_DIR}/cmake/CPM_${NEUROVIS_CPM_VERSION}.cmake")

if(NOT EXISTS "${NEUROVIS_CPM_FILE}")
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/cmake")
    file(
        DOWNLOAD
            "https://github.com/cpm-cmake/CPM.cmake/releases/download/v${NEUROVIS_CPM_VERSION}/CPM.cmake"
            "${NEUROVIS_CPM_FILE}"
        TLS_VERIFY ON
        STATUS NEUROVIS_CPM_DOWNLOAD_STATUS
    )

    list(GET NEUROVIS_CPM_DOWNLOAD_STATUS 0 NEUROVIS_CPM_DOWNLOAD_CODE)
    list(GET NEUROVIS_CPM_DOWNLOAD_STATUS 1 NEUROVIS_CPM_DOWNLOAD_MESSAGE)

    if(NOT NEUROVIS_CPM_DOWNLOAD_CODE EQUAL 0)
        file(REMOVE "${NEUROVIS_CPM_FILE}")
        message(FATAL_ERROR "Failed to download CPM.cmake: ${NEUROVIS_CPM_DOWNLOAD_MESSAGE}")
    endif()
endif()

include("${NEUROVIS_CPM_FILE}")
