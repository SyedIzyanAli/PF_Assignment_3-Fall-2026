#include <stdio.h>
#include <stdlib.h>

// This structure holds the details of ONE book.
struct Book
{

    int id;
    char title[100];
    float price;
    int quantity;
};

// Memory needed = number of books * size of one book.
struct Book *allocateBooks(int n)
{

    struct Book *books = malloc(n * sizeof(struct Book));

    // If malloc fails it already gives NULL, so just return it.
    return books;
}

void inputBooks(struct Book *books, int n)
{

    for (int i = 0; i < n; i++)
    {
        printf("\nBook %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &books[i].id);

        // %[^\n] reads everything until Enter, so the spaces in the title are also taken.
        // The space before % skips the Enter which is left from the previous scanf.
        printf("Title: ");
        scanf(" %99[^\n]", books[i].title);

        printf("Price: ");
        scanf("%f", &books[i].price);

        printf("Quantity: ");
        scanf("%d", &books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n)
{

    printf("\n%-6s %-30s %10s %5s\n", "ID", "Title", "Price", "Qty");

    for (int i = 0; i < n; i++)
    {
        printf("%-6d %-30s %10.2f %5d\n", books[i].id, books[i].title, books[i].price, books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n)
{

    float total = 0;

    for (int i = 0; i < n; i++)
    {
        total = total + (books[i].price * books[i].quantity);
    }

    return total;
}

int findMostExpensive(struct Book *books, int n)
{

    // Assume the first book is the most expensive, then compare with the others.
    int position = 0;

    for (int i = 1; i < n; i++)
    {
        if (books[i].price > books[position].price)
        {
            position = i;
        }
    }

    return position;
}

float calculateMedianPrice(struct Book *books, int n)
{

    // A temporary copy of the prices, because the books themselves must not be sorted.
    float *prices = malloc(n * sizeof(float));

    if (prices == NULL)
    {
        printf("Memory could not be allocated for the median.\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        prices[i] = books[i].price;
    }

    // Bubble sort on the copy: the biggest value goes to the end in every round.
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (prices[j] > prices[j + 1])
            {
                float temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    float median = 0;

    if (n % 2 == 1)
    {
        // Odd: the middle value.
        median = prices[n / 2];
    }
    else
    {
        // Even: the average of the two middle values.
        median = (prices[(n / 2) - 1] + prices[n / 2]) / 2;
    }

    free(prices);

    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount)
{

    float total_cost = 0;

    // *reorderCount changes the real variable of main, so start it from 0.
    *reorderCount = 0;

    for (int i = 0; i < n; i++)
    {
        if (books[i].quantity < 5)
        {
            int copies_to_order = 10 - books[i].quantity;

            // The supplier takes 80% of the listed price.
            float order_cost = copies_to_order * books[i].price * 0.8;

            printf("%s - order %d copies - Rs. %.2f\n", books[i].title, copies_to_order, order_cost);

            total_cost = total_cost + order_cost;
            *reorderCount = *reorderCount + 1;
        }
    }

    return total_cost;
}

int main()
{

    int number = 0;

    // Keep asking until the number is greater than zero.
    while (number <= 0)
    {
        printf("Number of books: ");

        // scanf gives 1 if it could read a number. If the user types letters, it gives 0
        // and the letters stay in the input, so remove them or the loop never ends.
        if (scanf("%d", &number) != 1)
        {
            while (getchar() != '\n')
            {
            }
            number = 0;
        }

        if (number <= 0)
        {
            printf("Please enter a number greater than zero.\n");
        }
    }

    // Memory is allocated only after the number is valid.
    struct Book *books = allocateBooks(number);

    if (books == NULL)
    {
        printf("Memory could not be allocated, terminating...\n");
        return 1;
    }

    inputBooks(books, number);

    displayBooks(books, number);

    printf("\nTotal inventory value: Rs. %.2f\n", calculateTotalValue(books, number));

    int expensive = findMostExpensive(books, number);
    printf("Most expensive book: %s (Rs. %.2f)\n", books[expensive].title, books[expensive].price);

    printf("Median price: Rs. %.2f\n", calculateMedianPrice(books, number));

    printf("Reorder report (stock below 5, restock to 10 copies):\n");

    int reorder_count = 0;
    float reorder_total = calculateReorderCost(books, number, &reorder_count);

    if (reorder_count == 0)
    {
        printf("No books need to be reordered.\n");
    }
    else
    {
        printf("Books to reorder: %d\n", reorder_count);
        printf("Total reorder cost: Rs. %.2f\n", reorder_total);
    }

    free(books);

    return 0;
}
