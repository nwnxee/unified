add_plugin(FastRegExp "FastRegExp.cpp")

# Boost.Regex is header-only (Boost 1.76 and later). Use the system's Boost headers when they are installed; otherwise
# fetch Boost.Regex alone and use it in standalone mode (no other Boost libraries needed).
find_package(Boost 1.77 QUIET CONFIG)
if (Boost_FOUND)
    message(STATUS "FastRegExp: using Boost ${Boost_VERSION} from ${Boost_INCLUDE_DIRS}")
    target_include_directories(FastRegExp SYSTEM PRIVATE ${Boost_INCLUDE_DIRS})
else()
    include(FetchContent)
    FetchContent_Declare(boost_regex
        URL https://github.com/boostorg/regex/archive/refs/tags/boost-1.89.0.tar.gz
        URL_HASH SHA256=97d6caa4c273883f6432a0914d4b77967adf665dfeb209c239b6315c5f7e06db
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        # Only the headers are wanted: point at a directory with no CMakeLists.txt so Boost's own build isn't added.
        SOURCE_SUBDIR include)
    FetchContent_MakeAvailable(boost_regex)
    message(STATUS "FastRegExp: using standalone Boost.Regex from ${boost_regex_SOURCE_DIR}")
    target_include_directories(FastRegExp SYSTEM PRIVATE ${boost_regex_SOURCE_DIR}/include)
    target_compile_definitions(FastRegExp PRIVATE BOOST_REGEX_STANDALONE)
endif()
