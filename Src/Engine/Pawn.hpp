#pragma once
#include "Actor.hpp"

class AController;

class APawn : public AActor
{
    STATIC_CLASS(APawn);

    CLASS_PROP(class AController*, Controller);

    template <typename T>
    T* GetController()
    {
        return (T*)Controller;
    }
};
