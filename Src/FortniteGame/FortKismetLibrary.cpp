#include "FortKismetLibrary.hpp"
#include "FortItemEntry.hpp"
#include "../Loot.hpp"

void UFortKismetLibrary::PickLootDropsHook(UObject* Object, FFrame* Stack, bool* Ret)
{
    FRAME_PROP_REF(TArray<FFortItemEntry>, OutLootToDrop);
    FRAME_PROP(FName, TierGroupName);
    FRAME_PROP(int32, WorldLevel);
    FRAME_PROP(int32, ForcedLootTier);
    FRAME_END();

    auto PickedLoot = Loot::PickLoot(TierGroupName, ForcedLootTier);
    for (auto& Thing : PickedLoot)
    {
        auto& Entry = OutLootToDrop.AddDefault<FFortItemEntry>();
        Entry.New(Thing.Item, Thing.Count);
    }

    *Ret = true;
}
