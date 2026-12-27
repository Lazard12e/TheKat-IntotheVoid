cmake_minimum_required(VERSION 3.6...4.3)

project(GAME)

# armeabi-v7a requires cpufeatures library
# include(AndroidNdkModules)
# android_ndk_import_module_cpufeatures()


# SDL sources are in a subfolder named "SDL"
add_subdirectory(SDL2/SDL)

# Compilation of companion libraries
add_subdirectory(SDL2/SDL_image)
add_subdirectory(SDL2/SDL_mixer)
add_subdirectory(SDL2/SDL_ttf)

# Your game and its CMakeLists.txt are in a subfolder named "src"
add_subdirectory(src)

