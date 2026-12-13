#include <stdbool.h>

#include "item_data.h"
#include "item.h"

const ItemData item_info_table[] = {
	(ItemData) {
		.name = "None",  
		.description = "No Description",
		.cost = 10,
		.class = ITEM_CLASS_NONE,
		.stackable = false,
	},
	(ItemData) {
		.name = "Placeholder Ring",
		.description = "Description\nfor Place\nholder the gods may not test us yet\nchildren but its for us Ring",
		.class = ITEM_CLASS_RING,
		.stackable = false,
		.cost = 10,
		.equipment = {
			.equipable = true,

		},
	},
	(ItemData) {
		.name = "Placeholder Helmet",
		.description = "Description0000 for Placeholder Helmet",
		.class = ITEM_CLASS_HELMET,
		.stackable = true,
		.cost = 10,
		.equipment = {
			.defense = { 50, 50, 50, 0, 0 },
			.equipable = true,
		},
	},
	(ItemData) {
		.name = "Placeholder Sword",
		.description = "Some kind of god of war This seems not to be really working but i would not say its really myi fault for this really ",
		.class = ITEM_CLASS_WEAPON,
		.cost = 10,
		.equipment = {
			.attack = { 100, 0, 0, 0, 0, 0 },
			.defense = { 0 },
			.equipable = true,
		},
	},
	(ItemData) {
		.name = "Boots of kek",
		.class = ITEM_CLASS_LEGS,
		.description = "idk kek i guess",
		.cost = 10,
		.equipment = {
			.equipable = true,
			.utility = { 50 },
			.defense = { 30, 15, 15, 2, 10, 0 },
			.attack = { 0 },
		},

	},
	(ItemData) {
		.name = "Potion of health",
		.class = ITEM_CLASS_MISC,
		.description = "Restores 20 health",
		.cost = 10,
		.stackable = true,
		.use = {
			.usable = true,
			.cooldown = SECONDS(10),
			.activate = item_use_health_potion,
			.timer = SECONDS(11),
		},
		.equipment = {
			0
		},

	},
};
