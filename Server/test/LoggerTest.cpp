#include <gtest/gtest.h>
#include <Logger.hpp>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

// -----------------------------------------------------------------------
// Helpers
// -----------------------------------------------------------------------

static std::string currentLogFilename()
{
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
    localtime_s(&tm, &t);

    std::ostringstream oss;
    oss << "logs/chat_" << std::put_time(&tm, "%Y-%m-%d_%H") << ".log";
    return oss.str();
}

static std::string readLogFile()
{
    std::ifstream file(currentLogFilename());
    std::ostringstream oss;
    oss << file.rdbuf();
    return oss.str();
}

// -----------------------------------------------------------------------
// Fixture — removes the logs/ directory after every test
// -----------------------------------------------------------------------

class LoggerTest : public ::testing::Test {
protected:
    void TearDown() override
    {
        // Logger destructor (end of each TEST_F block) drops spdlog and
        // closes the file handle before TearDown runs, so removal is safe.
        fs::remove_all("logs");
    }
};

// -----------------------------------------------------------------------
// Construction
// -----------------------------------------------------------------------

TEST_F(LoggerTest, ConstructorCreatesLogsDirectory)
{
    Logger logger;
    EXPECT_TRUE(fs::exists("logs"));
    EXPECT_TRUE(fs::is_directory("logs"));
}

TEST_F(LoggerTest, ConstructorCreatesLogFile)
{
    Logger logger;
    EXPECT_TRUE(fs::exists(currentLogFilename()));
}

// -----------------------------------------------------------------------
// No-throw guarantees
// -----------------------------------------------------------------------

TEST_F(LoggerTest, LogJoinDoesNotThrow)
{
    Logger logger;
    EXPECT_NO_THROW(logger.logJoin("alice", "127.0.0.1"));
}

TEST_F(LoggerTest, LogLeaveDoesNotThrow)
{
    Logger logger;
    EXPECT_NO_THROW(logger.logLeave("alice"));
}

TEST_F(LoggerTest, LogMessageDoesNotThrow)
{
    Logger logger;
    EXPECT_NO_THROW(logger.logMessage("alice", "hello world"));
}

TEST_F(LoggerTest, LogKickDoesNotThrow)
{
    Logger logger;
    EXPECT_NO_THROW(logger.logKick("alice"));
}

TEST_F(LoggerTest, LogTimeoutDoesNotThrow)
{
    Logger logger;
    EXPECT_NO_THROW(logger.logTimeout("alice"));
}

// -----------------------------------------------------------------------
// File content — spdlog flushes on every info write (flush_on = info)
// so the file is readable immediately after each log call.
// -----------------------------------------------------------------------

TEST_F(LoggerTest, LogJoinWritesUsernameAndIp)
{
    Logger logger;
    logger.logJoin("alice", "192.168.1.1");

    const std::string content = readLogFile();
    EXPECT_NE(content.find("JOIN alice"), std::string::npos);
    EXPECT_NE(content.find("192.168.1.1"), std::string::npos);
}

TEST_F(LoggerTest, LogLeaveWritesUsername)
{
    Logger logger;
    logger.logLeave("bob");

    EXPECT_NE(readLogFile().find("LEAVE bob"), std::string::npos);
}

TEST_F(LoggerTest, LogMessageWritesUsernameAndText)
{
    Logger logger;
    logger.logMessage("alice", "hello world");

    const std::string content = readLogFile();
    EXPECT_NE(content.find("alice"), std::string::npos);
    EXPECT_NE(content.find("hello world"), std::string::npos);
}

TEST_F(LoggerTest, LogKickWritesUsername)
{
    Logger logger;
    logger.logKick("mallory");

    EXPECT_NE(readLogFile().find("KICK mallory"), std::string::npos);
}

TEST_F(LoggerTest, LogTimeoutWritesUsername)
{
    Logger logger;
    logger.logTimeout("idle_user");

    EXPECT_NE(readLogFile().find("TIMEOUT idle_user"), std::string::npos);
}

// -----------------------------------------------------------------------
// Multiple entries are all written to the same file
// -----------------------------------------------------------------------

TEST_F(LoggerTest, MultipleLogCallsAllAppearInFile)
{
    Logger logger;
    logger.logJoin("alice", "10.0.0.1");
    logger.logMessage("alice", "hi there");
    logger.logLeave("alice");

    const std::string content = readLogFile();
    EXPECT_NE(content.find("JOIN alice"), std::string::npos);
    EXPECT_NE(content.find("hi there"), std::string::npos);
    EXPECT_NE(content.find("LEAVE alice"), std::string::npos);
}
