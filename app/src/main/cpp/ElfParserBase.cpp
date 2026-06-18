#pragma once
#include <iostream>
#include <memory>

// Assuming Il2Cpp is a base class defined elsewhere in your project.
// You will need to include its respective header file here.
#include "RegistrationFinder.h" 

namespace Il2CppDumper 
{
    class ElfBase : public Il2Cpp 
    {
    protected:
        // C# Streams map to std::iostream in C++. 
        // Using a reference or pointer since streams cannot be copied.
        std::iostream& stream;

        // Constructor matching the C# base initialization logic
        ElfBase(std::iostream& stream) : Il2Cpp(stream), stream(stream) {}

        // Pure virtual functions (equivalent to C# abstract methods)
        virtual void Load() = 0;
        virtual bool CheckSection() = 0;

    public:
        // Virtual destructor is mandatory for abstract base classes to prevent memory leaks
        virtual ~ElfBase() = default;

        // Override keyword enforces compiler checks just like C#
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
