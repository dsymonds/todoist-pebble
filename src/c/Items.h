#pragma once

#include <pebble.h>
#include "CustomFunctions.h"

// Item represents a single item in an item list.
typedef struct
{
    char* content;
    char* id;
    char* dueDate;
    int indentation;  // starts at zero
    bool checked;
    bool recurringTask;
} Item;

// ItemList is an array of items.
typedef struct
{
    Item* items;
    int length;
} ItemList;

void destroyItemList(ItemList* is);
ItemList* unSerializeItemList(char* itemNamesString, char* itemIDsString, char* itemDueDatesString, char* itemIndentationString);
