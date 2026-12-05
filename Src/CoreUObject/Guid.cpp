#include "Guid.hpp"
#include "../Engine/KismetMathLibrary.hpp"

void FGuid::New()
{
    A = UKismetMathLibrary::RandomInteger(INT32_MAX);
    B = UKismetMathLibrary::RandomInteger(INT32_MAX);
    C = UKismetMathLibrary::RandomInteger(INT32_MAX);
    D = UKismetMathLibrary::RandomInteger(INT32_MAX);
}
