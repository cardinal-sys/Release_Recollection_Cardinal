# 〈HOG Sentinel〉— このリポジトリ自身を Zephyr モジュールとして読ませる
if(CONFIG_CARDINAL_HOG_SENTINEL)
  zephyr_library()
  zephyr_library_sources(src/hog_sentinel.c)
  zephyr_library_include_directories(${CMAKE_SOURCE_DIR}/include)
endif()
