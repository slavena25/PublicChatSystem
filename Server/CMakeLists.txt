# -------------------- Server --------------------

set(SERVER_HEADERS
    include/ClientRegistry.hpp
    include/ClientRegistryInterface.hpp
    include/Logger.hpp
    include/LoggerInterface.hpp
    include/Server.hpp
    include/ServerInterface.hpp
    include/ServerConsole.hpp
    include/ServerConsoleInterface.hpp
    include/Session.hpp
    include/SessionInterface.hpp
)

add_executable(Server
    main.cpp
    source/Server.cpp
    source/Session.cpp
    source/ClientRegistry.cpp
    source/Logger.cpp
    source/ServerConsole.cpp

    ${SERVER_HEADERS}
    ${CHATSYSTEM_COMMON_HEADERS}
)

target_include_directories(Server
    PRIVATE
    include
    ${CHATSYSTEM_COMMON_INCLUDE_DIR}
)

target_link_libraries(Server
    PRIVATE
    asio::asio
    spdlog::spdlog
)

target_compile_definitions(Server
    PRIVATE
    ASIO_STANDALONE         # asio library included
    _WIN32_WINNT=0x0601     # definition that Windows 7+ should be used
)

# -------------------- Server Tests --------------------

set(SERVER_MOCK_HEADERS
    mock/ClientRegistryMock.hpp
    mock/LoggerMock.hpp
    mock/ServerConsoleMock.hpp
    mock/ServerMock.hpp
    mock/SessionMock.hpp
)

add_executable(ServerTests
    test/main.cpp
    test/ClientRegistryTest.cpp
    test/LoggerTest.cpp
    test/ServerConsoleTest.cpp
    test/ServerTest.cpp
    test/SessionTest.cpp

    source/Server.cpp
    source/Session.cpp
    source/ClientRegistry.cpp
    source/Logger.cpp
    source/ServerConsole.cpp

    ${SERVER_HEADERS}
    ${SERVER_MOCK_HEADERS}
    ${CHATSYSTEM_COMMON_HEADERS}
)

target_include_directories(ServerTests
    PRIVATE
    include
    mock
    ${CHATSYSTEM_COMMON_INCLUDE_DIR}
)

target_link_libraries(ServerTests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    GTest::gmock
    asio::asio
    spdlog::spdlog
)

target_compile_definitions(ServerTests
    PRIVATE
    ASIO_STANDALONE
    _WIN32_WINNT=0x0601
)

include(GoogleTest)
gtest_discover_tests(ServerTests)
