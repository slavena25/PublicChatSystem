cmake_minimum_required(VERSION 3.20)
project(ChatSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(asio CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

enable_testing()

# -------------------- Common --------------------
# Headers shared between the Server and Client modules.
set(CHATSYSTEM_COMMON_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/Common/include)

set(CHATSYSTEM_COMMON_HEADERS
    ${CHATSYSTEM_COMMON_INCLUDE_DIR}/Protocol.hpp
    ${CHATSYSTEM_COMMON_INCLUDE_DIR}/SocketUtils.hpp
)

add_subdirectory(Server)
add_subdirectory(Client)
