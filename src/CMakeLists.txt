add_library(NPTargetTemplate SHARED NPTargetTemplate.cxx NPTargetTemplate.h)
target_link_libraries(NPTargetTemplate PUBLIC ROOT::RIO ROOT::Tree ROOT::Physics ROOT::Imt ROOT::Hist ROOT::Net ROOT::RHTTP nptool NPRoot ${Geant4_LIBRARIES} ) 

add_library(NPG4TargetTemplate SHARED NPG4TargetTemplate.cxx NPG4TargetTemplate.h)
target_link_libraries(NPG4TargetTemplate PUBLIC ROOT::RIO ROOT::Tree ROOT::Physics ROOT::Imt ROOT::Hist ROOT::Net ROOT::RHTTP nptool NPRoot NPGeant4 NPTargetTemplate ${Geant4_LIBRARIES} ) 

install(DIRECTORY ./ DESTINATION ${CMAKE_INCLUDE_OUTPUT_DIRECTORY} FILES_MATCHING PATTERN "*.h" )
