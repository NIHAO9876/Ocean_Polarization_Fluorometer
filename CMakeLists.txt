# 最低CMake版本要求
cmake_minimum_required(VERSION 3.5.1)
 
# 项目名称
project(ethtest)
 
#添加debug信息，使得生成的可执行文件可以调试
#set(CMAKE_BUILD_TYPE DEBUG)
set(CMAKE_BUILD_TYPE "Release")
 
#使用通配符添加多个源文件
file(GLOB SRC_LIST "src/*.cpp")
 
#编译选项
add_compile_options(-std=c++11 -lpthread -lPocoNet -lPocoFoundation -ldl -lutil -lpython3.8)
 
# 头文件路径
include_directories("/home/ubuntu/文档/mydocuments/my_compile_files/arm_compile_c_p/arm_lib/include" "/home/ubuntu/文档/mydocuments/my_compile_files/arm_compile_c_p/src/Eigen")

include_directories("/home/ubuntu/文档/mydocuments/my_compile_files/python383/include/python3.8/cpython")
include_directories("/home/ubuntu/文档/mydocuments/my_compile_files/python383/include/python3.8")
include_directories("/home/ubuntu/文档/mydocuments/my_compile_files/python383/include")


#include library path
link_directories("/home/ubuntu/文档/mydocuments/my_compile_files/arm_compile_c_p/arm_lib/lib")
link_directories("/home/ubuntu/文档/mydocuments/my_compile_files/python383/lib")
link_directories("/home/ubuntu/文档/mydocuments/my_compile_files/python383/lib/python3.8")


set(CMAKE_SYSTEM_NAME Linux)


set(SDK_PATH /opt/Xilinx/SDK/2017.4)
set(PKG_CONFIG_LIBDIR ${SDK_PATH}/gnu/aarch32/lin/gcc-arm-linux-gnueabi/arm-linux-gnueabihf/lib)

set(TOOLCHAIN_PATH ${SDK_PATH}/gnu/aarch32/lin/gcc-arm-linux-gnueabi)
set(CMAKE_C_COMPILER ${TOOLCHAIN_PATH}/bin/arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_PATH}/bin/arm-linux-gnueabihf-g++)

#链接库
# link_libraries(event)
 
# 生成可执行的文件
add_executable(comp ${SRC_LIST})
target_link_libraries(comp PocoFoundation PocoNet pthread dl util python3.8)

# static library
# add_library(ethport STATIC ${SRC_LIST})

# share library
#add_library(ethport SHARED ${SRC_LIST})

#install dir
# INSTALL(TARGETS myrun mylib mystaticlib
#        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
#        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
#        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
# )
# install(TARGETS ethport
#         ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        
#         )
