#pragma once
#include "../Engine/PrimaryDataAsset.hpp"
#include "../Engine/DataTable.hpp"

class UFortPlaylist : public UPrimaryDataAsset
{
    STATIC_CLASS(UFortPlaylist);

    CLASS_PROP(TSoftObjectPtr<UDataTable>, LootTierData);
    CLASS_PROP(TSoftObjectPtr<UDataTable>, LootPackages);
};
