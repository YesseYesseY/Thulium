#include "FortInventory.hpp"
#include "FortPlayerController.hpp"
#include "FortBaseWeaponStats.hpp"

void AFortInventory::AddItem(UFortItemDefinition* ItemDef, int32 Count, bool ShouldUpdate)
{
    if (!ItemDef || !Count)
        return;

    if (Count == -1)
        Count = ItemDef->MaxStackSize;

    auto Item = (UFortWorldItem*)ItemDef->CreateTemporaryItemInstanceBP(Count);
    if (!Item)
        return;

    if (auto WeaponDef = ItemDef->Cast<UFortWeaponItemDefinition>())
    {
        if (auto Stats = WeaponDef->WeaponStatHandle.GetRow<FFortBaseWeaponStats>())
        {
            Item->ItemEntry.LoadedAmmo = Stats->ClipSize;
        }
    }

    Inventory.ItemInstances.Add(Item);
    Inventory.ReplicatedEntries.Add<FFortItemEntry>(Item->ItemEntry);

    if (ShouldUpdate)
        Update();
}

void AFortInventory::AddItem(FFortItemEntry& ItemEntry, bool ShouldUpdate)
{
    auto ItemDef = ItemEntry.ItemDefinition;
    if (!ItemDef)
        return;

    auto MaxStackSize = ItemDef->MaxStackSize;
    if (MaxStackSize > 1)
    {
        auto& Items = Inventory.ReplicatedEntries;
        for (int i = 0; i < Items.Num(); i++)
        {
            auto& Entry = Items.Get<FFortItemEntry>(i);
            if (Entry.ItemDefinition != ItemDef)
                continue;

            if (Entry.Count >= MaxStackSize)
                continue;

            int32 ToAdd = std::min(MaxStackSize - Entry.Count, ItemEntry.Count);
            ItemEntry.Count -= ToAdd;
            Entry.Count += ToAdd;
            Update(&Entry);

            if (ItemEntry.Count <= 0)
                break;
        }
    }

    if (ItemEntry.Count > 0)
    {
        auto Item = (UFortWorldItem*)ItemDef->CreateTemporaryItemInstanceBP(ItemEntry.Count);
        if (!Item)
            return;

        memcpy(&Item->ItemEntry, &ItemEntry, FFortItemEntry::Size());

        Inventory.ItemInstances.Add(Item);
        Inventory.ReplicatedEntries.Add<FFortItemEntry>(Item->ItemEntry);

        Update();
    }
}

bool AFortInventory::RemoveItem(const FGuid& ItemGuid, int32 Count)
{
    int32 Idx = -1;
    auto ItemEntry = FindItemEntry(ItemGuid, &Idx);
    if (!ItemEntry || Idx == -1)
        return false;

    if (Count >= ItemEntry->Count)
    {
        Inventory.ItemInstances.Remove(Idx);
        Inventory.ReplicatedEntries.Remove<FFortItemEntry>(Idx);
        Update();
    }
    else
    {
        ItemEntry->Count -= Count;
        Update(ItemEntry);
    }

    return true;
}
