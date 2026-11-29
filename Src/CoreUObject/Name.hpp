#pragma once
#include "../Basic.hpp"

class FName
{
private:
    union
    {
        struct
        {
            int32 ComparisonIndex;
            uint32 Number;
        };

        uint64 CompositeComparisonValue;
    };

public:
    inline FName() 
        : ComparisonIndex(0)
        , Number(0)
    {
    }

    FName(const wchar_t* Str);

    FString ToFString() const;
    std::string ToString() const;
    std::wstring ToWString() const;

    inline bool operator==(const FName& A) const { return CompositeComparisonValue == A.CompositeComparisonValue; }

    inline bool IsNone() const
    {
        return CompositeComparisonValue == 0;
    }
};

// C++ is so stupid
template<>
struct std::hash<FName>
{
    std::size_t operator()(const FName& name) const noexcept
    {
        return std::hash<uint64_t>{}(*(uint64_t*)this);
    }
};
