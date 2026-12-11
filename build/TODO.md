

Fix:
    - Maybe let them walk at you like stupid and then if they walk into a wall for some time then they pathmake

Features:
    - proper file management for maps (name input)
         
Long Term:
    - Cinematic view/Scripted events
    - Proper map loading
    - Saving
    - UI 
    - NPC, Questlines
    - Asset manager - map should have a asset enum which tells it what to loadmak
    - Audio


Important Notes/Plans for future structure:
    - Instead of having Inventory in GameState, I add them to the future Player/NPC struct, and the inventory loads as part of the NPC, Not on-interact
    - For shops, Inventory should maybe have a InventoryData where INVENTORY_TYPE/Dimensions/CellCount/Items(maybe...) are all located, this way it can be used for other things

Ideas:
    - Fulghor boss, which run through the arena casting holy light beneath him



Soon:
    - fix descriptions of skills with hover, just like with items | Done
    - items equip | Done

    - Gold system | done (minimal)
    - Entity drop system | done
    - (maybe) remove all the monster data from entity so entity can bereused, and instead make like a Character/Monster struct
    - fix the shop stacks
    - hitboxes sstay after death??? its only when killed with 'O' | done

    - text for quest update etc. (1/10) Max 3-4 per screen, like a small-notification | done

    - Dungeons, should work differently from normal maps I think
