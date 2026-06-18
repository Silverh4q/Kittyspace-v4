#include "MetadataStructures.h"
#include <cstring>

namespace Il2CppDumper
{
    // Implementation of any complex logic or constructors required by the structures
    
    // Explicit initialization helper for Il2CppGlobalMetadataHeader to safely zero out memory
    void ClearMetadataHeader(Il2CppGlobalMetadataHeader& header)
    {
        std::memset(&header, 0, sizeof(Il2CppGlobalMetadataHeader));
    }

    // Explicit initialization helper for Il2CppAssemblyNameDefinition to prevent garbage public key tokens
    void InitializeAssemblyName(Il2CppAssemblyNameDefinition& aname)
    {
        aname.nameIndex = 0;
        aname.cultureIndex = 0;
        aname.hashValueIndex = 0;
        aname.publicKeyIndex = 0;
        aname.hash_alg = 0;
        aname.hash_len = 0;
        aname.flags = 0;
        aname.major = 0;
        aname.minor = 0;
        aname.build = 0;
        aname.revision = 0;
        
        // Zero out the fixed native array layout 
        std::memset(aname.public_key_token, 0, sizeof(aname.public_key_token));
    }
}
