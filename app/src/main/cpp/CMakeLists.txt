cmake_minimum_required(VERSION 3.22.0)
project("kittyspace")

# Add native dynamic library for the injector application including offline components
add_library(kittydumper SHARED
    native-lib.cpp
    KittyMemory.cpp
    Dobby.cpp
    Dumper/DumpEngine.cpp
    
    # Offline Static Dumper Source Files
    Elf32Parser.cpp
    Elf64Parser.cpp
    SectionHelper.cpp
    RegistrationFinder.cpp
    MetadataResolver.cpp
    ArmUtils.cpp
    BinaryStream.cpp
    ElfParserBase.cpp
    Metadata.cpp
    MetadataParser.cpp
    MetadataStructures.cpp
    SearchSection.cpp
)

target_include_directories(kittydumper PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

find_library(log-lib log)

target_link_libraries(kittydumper
    ${log-lib}
)
