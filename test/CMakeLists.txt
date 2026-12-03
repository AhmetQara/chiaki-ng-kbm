
add_library(munit "${CMAKE_CURRENT_SOURCE_DIR}/munit/munit.c")
target_include_directories(munit PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/munit")

# MinGW's tmpfile() fails in some Windows/MSYS environments. MUnit uses it
# only to buffer test stderr, so disable that optional capture on Windows.
if(WIN32)
	target_compile_definitions(munit PRIVATE MUNIT_NO_BUFFER)
endif()

set(CHIAKI_UNIT_SOURCES
				main.c
				http.c
				rpcrypt.c
				gkcrypt.c
				takion.c
				seqnum.c
				keystate.c
				feedback.c
				reorderqueue.c
				fec.c
				test_log.c
				test_log.h
				bitstream.c
				regist.c)

if(NOT CHIAKI_LIB_ENABLE_MBEDTLS)
	list(APPEND CHIAKI_UNIT_SOURCES aia.c)
endif()

if(CHIAKI_ENABLE_FFMPEG_DECODER)
	list(APPEND CHIAKI_UNIT_SOURCES ffmpegdecoder.c)
endif()

add_executable(chiaki-unit ${CHIAKI_UNIT_SOURCES})
add_test(NAME unit COMMAND chiaki-unit)

target_link_libraries(chiaki-unit chiaki-lib munit)

if(CHIAKI_ENABLE_FFMPEG_DECODER)
	target_link_libraries(chiaki-unit FFMPEG::avcodec FFMPEG::avutil)
endif()

# KBM driving policy has no GUI/session/hardware dependencies.
add_executable(chiaki-kbm-unit kbm_driving.cpp)
target_include_directories(chiaki-kbm-unit PRIVATE ../gui/include ../lib/include)
set_target_properties(chiaki-kbm-unit PROPERTIES CXX_STANDARD 17)
add_test(NAME kbm-driving COMMAND chiaki-kbm-unit)

if(CHIAKI_ENABLE_GUI)
	find_package(Qt6 REQUIRED COMPONENTS Gui)
	add_executable(chiaki-kbm-keybindings kbm_keybindings.cpp)
	target_include_directories(chiaki-kbm-keybindings PRIVATE ../gui/include)
	target_link_libraries(chiaki-kbm-keybindings Qt::Gui)
	add_test(NAME kbm-keybindings COMMAND chiaki-kbm-keybindings)
endif()
