# -------------------- Client --------------------

set(CLIENT_HEADERS
    include/ChatClient.hpp
    include/ChatClientInterface.hpp
)

add_executable(Client
    main.cpp
    source/ChatClient.cpp

    ${CLIENT_HEADERS}
    ${CHATSYSTEM_COMMON_HEADERS}
)

target_include_directories(Client
    PRIVATE
    include
    ${CHATSYSTEM_COMMON_INCLUDE_DIR}
)

target_link_libraries(Client
    PRIVATE
    asio::asio
    spdlog::spdlog
)

target_compile_definitions(Client
    PRIVATE
    ASIO_STANDALONE         # asio library included
    _WIN32_WINNT=0x0601     # definition that Windows 7+ should be used
)

# -------------------- Client Tests --------------------

set(CLIENT_MOCK_HEADERS
    mock/ChatClientMock.hpp
)

add_executable(ClientTests
    test/main.cpp
    test/ChatClientTest.cpp

    ${CLIENT_HEADERS}
    ${CLIENT_MOCK_HEADERS}
    ${CHATSYSTEM_COMMON_HEADERS}
)

target_include_directories(ClientTests
    PRIVATE
    include
    mock
    ${CHATSYSTEM_COMMON_INCLUDE_DIR}
)

target_link_libraries(ClientTests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    GTest::gmock
    asio::asio
    spdlog::spdlog
)

target_compile_definitions(ClientTests
    PRIVATE
    ASIO_STANDALONE
    _WIN32_WINNT=0x0601
)

include(GoogleTest)
gtest_discover_tests(ClientTests)
