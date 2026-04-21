#include <stdio.h>
#include <string.h>
#include "ShoppingCart.h"

void PrintMenu(void)
{
   printf("\nMENU\n");
   printf("a - Add item to cart\n");
   printf("r - Remove item from cart\n");
   printf("c - Change item quantity\n");
   printf("i - Output items' descriptions\n");
   printf("o - Output shopping cart\n");
   printf("q - Quit\n");
}

ShoppingCart ExecuteMenu(char choice, ShoppingCart cart)
{
   ItemToPurchase item;
   char name[50];
   char c;

   MakeItemBlank(&item);

   switch(choice)
   {
      case 'a':
      printf("\nADD ITEM TO CART\n");
      printf("Enter the item name:\n");
      fgets(item.itemName, sizeof(item.itemName), stdin);
      item.itemName[strcspn(item.itemName, "\n")] = '\0';

      printf("Enter the item description:\n");
      fgets(item.itemDescription, sizeof(item.itemDescription), stdin);
      item.itemDescription[strcspn(item.itemDescription, "\n")] = '\0';

      printf("Enter the item price:\n");
      scanf("%d", &item.itemPrice);

      printf("Enter the item quantity:\n");
      scanf("%d", &item.itemQuantity);

      c = getchar();
      while (c != '\n' && c != EOF)
      {
         c = getchar();
      }

      cart = AddItem(item, cart);
      break;

      case 'r':
      printf("\nREMOVE ITEM FROM CART\n");
      printf("Enter name of item to remove:\n");
      fgets(name, sizeof(name), stdin);
      name[strcspn(name, "\n")] = '\0';

      cart = RemoveItem(name, cart);
      break;

      case 'c':
      printf("\nCHANGE ITEM QUANTITY\n");
      printf("Enter the item name:\n");
      fgets(item.itemName, sizeof(item.itemName), stdin);
      item.itemName[strcspn(item.itemName, "\n")] = '\0';

      printf("Enter the new quantity:\n");
      scanf("%d", &item.itemQuantity);

      c = getchar();
      while (c != '\n' && c != EOF)
      {
         c = getchar();
      }

      cart = ModifyItem(item, cart);
      break;

      case 'i':
      printf("\nOUTPUT ITEMS' DESCRIPTIONS\n");
      PrintDescriptions(cart);
      printf("\n");
      break;

      case 'o':
      printf("\nOUTPUT SHOPPING CART\n");
      PrintTotal(cart);
      printf("\n");
      break;

      case 'q':
      break;
      
   }
   return cart;
}

int main(void)
{
   ShoppingCart cart;
   char choice;
   char c;

   cart.cartSize = 0;

   printf("Enter customer's name:\n");
   fgets(cart.customerName, sizeof(cart.customerName), stdin);
   cart.customerName[strcspn(cart.customerName, "\n")] = '\0';

   printf("Enter today's date:\n");
   fgets(cart.currentDate, sizeof(cart.currentDate), stdin);
   cart.currentDate[strcspn(cart.currentDate, "\n")] = '\0';

   printf("\nCustomer name: %s\n", cart.customerName);
   printf("Today's date: %s\n", cart.currentDate);

   do
   {
      PrintMenu();
      printf("\nChoose an option:\n");
      scanf(" %c", &choice);

      c = getchar();
      while (c != '\n' && c != EOF)
      {
         c = getchar();
      }

      while (choice != 'a' && choice != 'r' && choice != 'c' && choice != 'i' && choice != 'o' && choice != 'q')
      {
         printf("\nChoose an option:");
         scanf(" %c", &choice);

         c = getchar();
         while (c != '\n' && c != EOF)
         {
            c = getchar();
         }
      }

      cart = ExecuteMenu(choice, cart);
   } while (choice != 'q');
   return 0;
}
