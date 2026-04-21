#include <stdio.h>
#include <string.h>
#include "ShoppingCart.h"

ShoppingCart AddItem(ItemToPurchase item, ShoppingCart cart)
{
   if (cart.cartSize < 10)
   {
      cart.cartItems[cart.cartSize] = item;
      cart.cartSize++;
   }
   return cart;
}

ShoppingCart RemoveItem(char itemName[], ShoppingCart cart)
{
   int i, j;
   int found = 0;

   for(i = 0; i < cart.cartSize; i++)
   {
      if (strcmp(cart.cartItems[i].itemName, itemName) == 0)
      {
         found = 1;
         for (j = i; j < cart.cartSize - 1; j++)
         {
            cart.cartItems[j] = cart.cartItems[j+1];
         }
         cart.cartSize--;
         break;
      }
   }

   if (!found)
   {
      printf("Item not found in cart. Nothing removed.\n");
   }
   return cart;
}

ShoppingCart ModifyItem(ItemToPurchase item, ShoppingCart cart)
{
   int i;
   int found = 0;

   for (i = 0; i < cart.cartSize; i++)
   {
      if (strcmp(cart.cartItems[i].itemName, item.itemName) == 0)
      {
         found = 1;

         if (strcmp(item.itemDescription, "none") != 0)
         {
            strcpy(cart.cartItems[i].itemDescription, item.itemDescription);
         }

         if (item.itemPrice != 0)
         {
            cart.cartItems[i].itemPrice = item.itemPrice;
         }

         if (item.itemQuantity != 0)
         {
            cart.cartItems[i].itemQuantity = item.itemQuantity;
         }
         break;
      }
   }

   if (!found)
   {
      printf("Item not found in cart. Nothing modified.\n");
   }

   return cart;
}

int GetNumItemsInCart(ShoppingCart cart)
{
   int i;
   int totalQuantity = 0;

   for (i = 0; i < cart.cartSize; i++)
   {
      totalQuantity += cart.cartItems[i].itemQuantity;
   }
   return totalQuantity;
}

int GetCostOfCart(ShoppingCart cart)
{
   int i;
   int totalCost = 0;

   for (i = 0; i < cart.cartSize; i++)
   {
      totalCost += cart.cartItems[i].itemPrice * cart.cartItems[i].itemQuantity;
   }
   return totalCost;
}


void PrintTotal(ShoppingCart cart)
{
      int i;

      printf("%s's Shopping Cart - %s\n", cart.customerName, cart.currentDate);
      printf("Number of Items: %d\n\n", GetNumItemsInCart(cart));
      
      if (cart.cartSize == 0)
      {
         printf("SHOPPING CART IS EMPTY\n\n");
      }
      else
      {
         for (i = 0; i < cart.cartSize; i++)
         {
            PrintItemCost(cart.cartItems[i]);
         }
         printf("\n");
      }
      printf("Total: $%d\n", GetCostOfCart(cart));
}

void PrintDescriptions(ShoppingCart cart)
{
   int i;

   printf("%s's Shopping Cart - %s\n\n", cart.customerName, cart.currentDate);
   printf("Item Descriptions\n");

   if (cart.cartSize == 0)
   {
      printf("SHOPPING CART IS EMPTY\n");
   }
   else
   {
      for (i = 0; i < cart.cartSize; i++)
      {
         PrintItemDescription(cart.cartItems[i]);
      }
   }
}
