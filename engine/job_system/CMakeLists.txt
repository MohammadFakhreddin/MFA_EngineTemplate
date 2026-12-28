# mfa::jobs: Thread pool and job system.

add_library(mfa_jobs STATIC
    JobSystem.hpp
    JobSystem.cpp
    ScopeLock.hpp
    ScopeLock.cpp
    ScopeProfiler.hpp
    ScopeProfiler.cpp
    ThreadPool.hpp
    ThreadPool.cpp
    ThreadSafeQueue.hpp
)
add_library(mfa::jobs ALIAS mfa_jobs)
set_target_properties(mfa_jobs PROPERTIES FOLDER "mfa")

target_include_directories(mfa_jobs PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(mfa_jobs PUBLIC
    mfa::bedrock
)

find_package(Threads REQUIRED)
target_link_libraries(mfa_jobs PUBLIC Threads::Threads)
