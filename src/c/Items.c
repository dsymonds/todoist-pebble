#include <pebble.h>
#include "Items.h"

void destroyItemList(ItemList* is)
{
    if (!is)
        return;

    for(int i=0;i < is->length;i++)
    {
        Item item = is->items[i];
        free(item.content);
        free(item.id);
        free(item.dueDate);
    }
    free(is->items);
    free(is);
}

ItemList* unSerializeItemList(char* itemNamesString, char* itemIDsString, char* itemDueDatesString, char* itemIndentationString)
{
    ItemList* itemList = malloc(sizeof(ItemList));

    char** contents = splitString(itemNamesString, '|', &itemList->length);
    char** itemIDs = splitString(itemIDsString, '|', &itemList->length);
    char** itemDueDates = splitString(itemDueDatesString, '|', &itemList->length);
    char** indentation = splitString(itemIndentationString, '|', &itemList->length);

    itemList->items = malloc(itemList->length * sizeof(Item));
    for (int i=0;i < itemList->length;i++)
    {
        Item* item = &itemList->items[i];
        item->content = contents[i];
        item->id = itemIDs[i];
        item->dueDate = itemDueDates[i];
        item->indentation = atoi(indentation[i]) - 1;
        free(indentation[i]);
        item->checked = false;
    }

    return itemList;
}
