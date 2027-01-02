cmake_minimum_required(VERSION 3.30)
project(Lodestone.Core)

set(CMAKE_CXX_STANDARD 23)

set(FILES
        include/Lodestone.Core/Lodestone.h
        src/Lodestone.cpp
        src/LodestoneExtension.cpp
        include/Lodestone.Core/LodestoneExtension.h
        include/Lodestone.Core/loader/ExtensionLoader.h
        include/Lodestone.Core/loader/NativeExtensionLoader.h
        include/Lodestone.Core/loader/StaticExtensionLoader.h
        include/Lodestone.Core/loader/LibraryHandle.h
        src/loader/ExtensionLoader.cpp
        src/loader/NativeExtensionLoader.cpp
        src/loader/StaticExtensionLoader.cpp
        src/loader/LibraryHandle.cpp
        src/loader/exception/LoadLibraryException.cpp
        include/Lodestone.Core/loader/exception/LoadLibraryException.h
        src/loader/exception/UnloadLibraryException.cpp
        include/Lodestone.Core/loader/exception/UnloadLibraryException.h
        src/loader/exception/LibraryException.cpp
        include/Lodestone.Core/loader/exception/LibraryException.h
        include/Lodestone.Core/version/VersionRegistry.h
        src/version/VersionRegistry.cpp
)

if (BUILD_SHARED_LIBS)
    add_library(Lodestone.Core SHARED ${FILES})
else ()
    add_library(Lodestone.Core STATIC ${FILES})
endif ()
target_include_directories(Lodestone.Core PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(Lodestone.Core PRIVATE Lodestone.Common gtl)
target_link_libraries(Lodestone.Core PUBLIC Lodestone.Threading)
setupLinter(Lodestone.Core)
setupDoxygen()
