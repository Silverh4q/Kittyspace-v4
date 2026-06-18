#pragma once
#include <iostream>
#include <memory>
#include "RegistrationFinder.h"

namespace Il2CppDumper 
{
    class ElfBase : public Il2Cpp 
    {
    protected:
        ElfBase(std::iostream& stream) : Il2Cpp(stream) {}

        virtual void Load() = 0;
        virtual bool CheckSection() = 0;

    public:
        virtual ~ElfBase() = default;

        bool CheckDump() override 
        {
            return !CheckSection();
        }

        void Reload() 
        {
            Load();
        }
    };
}
