file(GLOB_RECURSE NN_ATK_HEADERS CONFIGURE_DEPENDS
  include/*.h
)
file(GLOB_RECURSE NN_ATK_SOURCES CONFIGURE_DEPENDS
  src/*.cpp
)

add_library(nn_atk STATIC ${NN_ATK_SOURCES})

target_sources(nn_atk PUBLIC
  FILE_SET HEADERS
  BASE_DIRS include/
  FILES ${NN_ATK_HEADERS}
)

set_target_properties(nn_atk PROPERTIES VERIFY_INTERFACE_HEADER_SETS ON)

nnware_ver(nn_atk)
target_compile_options(nn_atk PRIVATE ${NNWARE_COMPILE_FLAGS})
nnware_header_verification_compile_options(nn_atk)

# The atk types that are shared with the game's audio library (nn::atk::MixParameter,
# nn::atk::OutputDevice, nn::atk::SoundHandle) are declared by its headers.
target_include_directories(nn_atk PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/../../../aal/include
  ${CMAKE_CURRENT_SOURCE_DIR}/../../../sead/include
  ${CMAKE_CURRENT_SOURCE_DIR}/../../../nnsdk/include
)
