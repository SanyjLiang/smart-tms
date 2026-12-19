# CMakeList.txt: tms-c1-common 的 CMake 项目，在此处包括源代码并定义
# 项目特定的逻辑。
#
cmake_minimum_required (VERSION 3.8)

# 该目录单独作为顶层工程打开时（例如 VS 直接打开此文件夹），
# 补齐原来由上级 CMakeLists.txt 提供的工程定义、变量和选项。
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	project(tms-c1-common LANGUAGES C CXX)

	set(CMAKE_CXX_STANDARD 17)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)

	if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
		set(CMAKE_BUILD_TYPE Debug)
	endif()

	if(CMAKE_SIZEOF_VOID_P EQUAL 8)
		set(ZO_LB_NAME "lib64")
	else()
		set(ZO_LB_NAME "lib")
	endif()

	if(CMAKE_BUILD_TYPE MATCHES "^(Release|RelWithDebInfo|MinSizeRel)$")
		set(ZO_BT "r")
		set(ZO_LBT_NAME "release")
	else()
		set(ZO_BT "d")
		set(ZO_LBT_NAME "debug")
	endif()

	get_filename_component(ZO_DY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../lib-dy/${ZO_LB_NAME}/${ZO_LBT_NAME}" ABSOLUTE)

	option(USE_XLNT "use xlnt" ON)
	option(USE_DFS "use fastdfs" ON)
	option(USE_YML "use yaml" ON)
	option(USE_REDIS "use redis" ON)
	option(USE_ROCKETMQ "use rocketmq" ON)
	option(USE_MONGO "use mongodb" ON)
	option(USE_PDF "use libharu pdf" ON)

	# 与上级 CMakeLists.txt 保持一致：选项对应的宏定义
	if(USE_XLNT)
		add_definitions(-DUSE_XLNT)
	endif()
	if(USE_DFS)
		add_definitions(-DUSE_DFS)
	endif()
	if(USE_YML)
		add_definitions(-DUSE_YML)
	endif()
	if(USE_REDIS)
		add_definitions(-DUSE_REDIS)
	endif()
	if(USE_ROCKETMQ)
		add_definitions(-DUSE_ROCKETMQ)
	endif()
	if(USE_MONGO)
		add_definitions(-DUSE_MONGO)
	endif()
	if(USE_PDF)
		add_definitions(-DUSE_PDF)
	endif()

	add_definitions(-DOATPP_SWAGGER_SERVICE_NAME="tms-c1-common for windows")
	add_definitions(-DOATPP_SWAGGER_RES_PATH="res")
	add_definitions(-DUUID_SYSTEM_GENERATOR)
endif()

# 上级工程和单独打开时都可用的源码根目录
get_filename_component(ZO_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# 设置文件名称
set (appName tms-c1-common)

# 包含库目录
include_directories ("./")
include_directories ("../lib-oatpp/include")
include_directories ("../lib-mysql/include")
include_directories ("../lib-common/include")

# 链接库路径，程序运行的时候也在这里找
link_directories (${PROJECT_BINARY_DIR}/lib-oatpp)
link_directories (${PROJECT_BINARY_DIR}/lib-mysql)
link_directories (${PROJECT_BINARY_DIR}/lib-common)
# 如果是Linux环境
if(UNIX)
	link_directories (${ZO_ROOT_DIR}/lib-common/lib64)
	link_directories (${ZO_ROOT_DIR}/lib-oatpp/lib64)
	link_directories (${ZO_ROOT_DIR}/lib-dy/lib64)
# 如果是Windows环境
elseif(WIN32)
	link_directories (${ZO_ROOT_DIR}/lib-common/${ZO_LB_NAME}/${ZO_LBT_NAME})
	link_directories (${ZO_ROOT_DIR}/lib-oatpp/${ZO_LB_NAME}/openssl)
	link_directories (${ZO_ROOT_DIR}/lib-oatpp/${ZO_LB_NAME}/${ZO_LBT_NAME})
	link_directories (${ZO_ROOT_DIR}/lib-mysql/${ZO_LB_NAME}/vs14/${ZO_LBT_NAME})
endif()

# 获取要编译的源代码（排除构建目录里的临时 cpp）
file (GLOB_RECURSE SC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
list (FILTER SC_FILES EXCLUDE REGEX "/out/")
list (REMOVE_ITEM SC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/stdafx.cpp")

# 设置预编译标头：单独打开本目录时，上级定义的宏不存在，这里补一个同版本宏
if(WIN32 AND NOT COMMAND ADD_MSVC_PRECOMPILED_HEADER)
	macro(ADD_MSVC_PRECOMPILED_HEADER PrecompiledHeader PrecompiledSource SourcesVar)
		if(MSVC)
			get_filename_component(PrecompiledBasename "${PrecompiledHeader}" NAME_WE)
			set(PrecompiledBinary "${CMAKE_CURRENT_BINARY_DIR}/${PrecompiledBasename}.pch")
			set(Sources ${${SourcesVar}})
			set_source_files_properties("${PrecompiledSource}" PROPERTIES
				COMPILE_FLAGS "/Yc\"${PrecompiledHeader}\" /Fp\"${PrecompiledBinary}\""
				OBJECT_OUTPUTS "${PrecompiledBinary}")
			set_source_files_properties(${Sources} PROPERTIES
				COMPILE_FLAGS "/Yu\"${PrecompiledHeader}\" /FI\"${PrecompiledHeader}\" /Fp\"${PrecompiledBinary}\""
				OBJECT_DEPENDS "${PrecompiledBinary}")
			list(APPEND ${SourcesVar} "${PrecompiledSource}")
		endif()
	endmacro()
endif()
if(WIN32)
	ADD_MSVC_PRECOMPILED_HEADER("stdafx.h" "stdafx.cpp" SC_FILES)
endif()

# 单独打开本目录时，把依赖的静态库也纳入本次构建，
# 否则 target_link_libraries 里的 lib-common 等会被当成普通库名，
# 链接器去找 lib-common.lib 从而报 LNK1104。
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	add_subdirectory("${ZO_ROOT_DIR}/lib-oatpp" "${CMAKE_CURRENT_BINARY_DIR}/lib-oatpp")
	add_subdirectory("${ZO_ROOT_DIR}/lib-mysql" "${CMAKE_CURRENT_BINARY_DIR}/lib-mysql")
	add_subdirectory("${ZO_ROOT_DIR}/lib-common" "${CMAKE_CURRENT_BINARY_DIR}/lib-common")
endif()

# 编译可执行文件
add_executable (${appName} ${SC_FILES})

# 发布Swagger文档包宏定义
if(DEFINED _RELEASE_DOC_)
	target_compile_definitions(${appName} PRIVATE _RELEASE_DOC_)
endif()

# 添加/bigobj选项
if(MSVC)
	target_compile_options(${appName} PRIVATE /bigobj)
endif()

# 链接自定义静态库模块
target_link_libraries (${appName} "lib-common" "lib-oatpp" "lib-mysql")

# 链接其他库依赖库，如：你要链接libpthread直接写成pthread
if (UNIX)
	target_link_libraries (${appName} jsoncpp pthread stdc++fs OpenSSL::SSL CURL::libcurl uuid)
else()
	target_link_libraries (${appName} libcrypto libssl ws2_32)
endif()
target_link_libraries (${appName} oatpp-websocket oatpp-swagger oatpp )
target_link_libraries (${appName} mysqlcppconn )
# 链接xlnt
if(USE_XLNT)
	if(ZO_BT STREQUAL "r" OR UNIX)
		target_link_libraries (${appName} xlnt )
	else()
		target_link_libraries (${appName} xlntd )
	endif()
	message (STATUS "${appName}: link xlnt lib")
endif()
# 链接fastdfs
if(USE_DFS)
	if (UNIX)
		target_link_libraries (${appName} fdfsclient fastcommon )
	endif()
	message (STATUS "${appName}: link fdfsclient lib")
endif()
# 链接ymal
if(USE_YML)
	if(ZO_BT STREQUAL "r" OR UNIX)
		target_link_libraries (${appName} yaml-cpp )
	else()
		target_link_libraries (${appName} yaml-cppd )
	endif()
	message (STATUS "${appName}: link yamlcpp lib")
endif()
# 链接nacos
if(USE_NACOS)
	if (UNIX)
		target_link_libraries (${appName} nacos-cli )
	endif()
	message (STATUS "${appName}: link nacos lib")
endif()
# 链接redis
if(USE_REDIS)
	if (WIN32)
		if(ZO_BT STREQUAL "r")
			target_link_libraries (${appName} redis++ hiredis )
		else()
			target_link_libraries (${appName} redis++ hiredisd )
		endif()
	else()
		target_link_libraries (${appName} redis++ hiredis )
	endif()
	message (STATUS "${appName}: link redis lib")
endif()
# 链接RocketMQ
if(USE_ROCKETMQ)
	if (WIN32)
		target_link_libraries (${appName} rocketmq-client-cpp )
	else()
		target_link_libraries (${appName} rocketmq )
	endif()
	message (STATUS "${appName}: link rocketmq lib")
endif()
# 链接MongoDB
if(USE_MONGO)
	if (WIN32)
		if(ZO_BT STREQUAL "r")
			target_link_libraries (${appName} bsoncxx-v_noabi-rhi-md mongocxx-v_noabi-rhi-md )
		else()
			target_link_libraries (${appName} bsoncxx-v_noabi-dhi-mdd mongocxx-v_noabi-dhi-mdd )
		endif()
	else()
		target_link_libraries (${appName} z resolv mongocxx-static mongoc2 bsoncxx-static bson2 utf8proc nacos-cli )
	endif()
	message (STATUS "${appName}: link mongodb lib")
endif()
# 链接AliyunSms
if(USE_ALISMS)
	if (UNIX)
		target_link_libraries (${appName} alibabacloud-sdk-core alibabacloud-sdk-dysmsapi alibabacloud-sdk-dypnsapi )
	endif()
	message (STATUS "${appName}: link aliyun sms lib")
endif()
# 链接PDF库
if(USE_PDF)
	if (UNIX)
		target_link_libraries (${appName} hpdf png16 z ZXing)
	else()
		target_link_libraries (${appName} hpdf ZXing)
		if(ZO_BT STREQUAL "r")
			target_link_libraries (${appName} libpng16 )
		else()
			target_link_libraries (${appName} libpng16d )
		endif()
	endif()
	message (STATUS "${appName}: link hpdf lib")
endif()

# 复制配置到调试时可执行文件所在的目录
# RSA公钥证书
file (COPY "public.pem" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
# Swagger资源
if (NOT DEFINED CLOSE_SWAGGER_DOC)
	file (GLOB swaggerRes "../lib-oatpp/include/oatpp-swagger/res/*")
	file (COPY ${swaggerRes} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/res)
endif()
# 中文词典
file (COPY "zh-dict.yaml" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
# 模板文件目录
file (GLOB tplDir "tpl/*")
file (COPY ${tplDir} DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/tpl")
# 字体文件目录
file (GLOB fontsDir "fonts/*")
file (COPY ${fontsDir} DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/fonts")
# Docker部署配置文件
file (COPY "docker-compose.yml" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file (COPY "Dockerfile" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
# Ubuntu系统特殊处理
if(IS_UBUNTU)
	# 复制动态库到可执行文件目录
	file (GLOB dylibdir "${ZO_ROOT_DIR}/lib-dy/lib64/*")
	file (COPY ${dylibdir} DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
endif()
# Windows平台特殊处理
if(WIN32)
	# 复制dll文件到可执行文件目录
	file (GLOB_RECURSE dycopy ${ZO_DY_DIR}/*.dll)
	file (COPY ${dycopy} DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
	# 复制项目配置到可执行文件目录
	file (GLOB conf "conf/*")
	file (COPY ${conf} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/conf)
endif()

# 安装文件
# 可执行文件
install (TARGETS ${appName} RUNTIME DESTINATION ${appName})
# RSA公钥证书
install (FILES "public.pem" DESTINATION ${appName})
# Swagger资源
if (NOT DEFINED CLOSE_SWAGGER_DOC)
	install (DIRECTORY "${ZO_ROOT_DIR}/lib-oatpp/include/oatpp-swagger/res" DESTINATION ${appName})
endif()
# 中文词典
install (FILES "zh-dict.yaml" DESTINATION ${appName})
# 模板文件目录
install (DIRECTORY "tpl" DESTINATION ${appName})
# 字体文件目录
install (DIRECTORY "fonts" DESTINATION ${appName})
# Docker部署配置文件
install (FILES "docker-compose.yml" DESTINATION ${appName})
install (FILES "Dockerfile" DESTINATION ${appName})
# UNIX平台特殊处理
if(UNIX)
	# 复制第三方动态链接库
	install (DIRECTORY "${ZO_ROOT_DIR}/lib-dy/lib64/" DESTINATION lib FILES_MATCHING PATTERN "*.so*")
	# 复制启动脚本
	install (PROGRAMS ${ZO_ROOT_DIR}/run-front.sh ${ZO_ROOT_DIR}/run-back.sh DESTINATION ${appName})
endif()
# Windows平台特殊处理
if(WIN32)
	# 复制dll文件到可执行文件目录
	install (DIRECTORY "${ZO_DY_DIR}/" DESTINATION ${appName} FILES_MATCHING PATTERN "*.dll")
	# 复制项目配置到可执行文件目录
	install (DIRECTORY "conf" DESTINATION ${appName})
endif()