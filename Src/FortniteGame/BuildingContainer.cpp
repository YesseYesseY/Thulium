#include "../Engine/KismetMathLibrary.hpp"
#include "../Loot.hpp"
#include "BuildingContainer.hpp"
#include "FortPickup.hpp"
#include "FortKismetLibrary.hpp"

void ABuildingContainer::SpawnLootHook(ABuildingContainer* This)
{
    static std::unordered_map<FName, FName> TierGroupRedirects = {
        { FName(L"Loot_Treasure"), FName(L"Loot_AthenaTreasure") },
        { FName(L"Loot_Ammo"), FName(L"Loot_AthenaAmmoLarge") },
    };

    FName TierGroup = This->SearchLootTierGroup;
    if (TierGroupRedirects.contains(TierGroup))
        TierGroup = TierGroupRedirects[TierGroup];

    auto Loot = Loot::PickLoot(TierGroup);

    auto Pos = UKismetMathLibrary::TransformLocation(This->GetTransform(), This->LootSpawnLocation_Athena);

    for (auto& Pick : Loot)
    {
        auto Pickup = AFortPickup::Spawn(Pos);
        Pickup->SetItemDef(Pick.Item, Pick.Count);
        Pickup->FillAmmo();
        Pickup->TossFromContainer(This);
    }
}
