#include <stdio.h>
float calculate_fine(int late_days, float book_price)
{
    float fine = 0;

    if (late_days <= 0)
    {
        fine = 0;
    }
    else if (late_days <= 7)
    {
        fine = late_days * 2;                     
    }
    else if (late_days <= 14)
    {
        fine = 7 * 2 + (late_days - 7) * 5;       
    }
    else
    {
        fine = 7 * 2 + 7 * 5 + (late_days - 14) * 10;  
    }
    if (fine > book_price)
    {
        fine = book_price;
    }

    return fine;
}

int main()
{
    int category, books, days_kept, allowed_days, late_days;
    float price, fine_one, total_fine, concession, final_amount;
    char again;

    printf("=====================================\n");
    printf("      LIBRARY FINE CALCULATOR\n");
    printf("=====================================\n");

    do
    {
        concession = 0;

        /* ---------- input member category ---------- */
        printf("\nSelect member category\n");
        printf("1. Student   (14 days allowed)\n");
        printf("2. Faculty   (30 days allowed, 50%% concession on fine)\n");
        printf("3. Outsider  (7 days allowed)\n");
        printf("Enter choice: ");

        while (scanf("%d", &category) != 1 || category < 1 || category > 3)
        {
            while (getchar() != '\n');      /* clear wrong input */
            printf("Invalid choice! Please enter 1, 2 or 3: ");
        }

        switch (category)
        {
            case 1: allowed_days = 14; break;
            case 2: allowed_days = 30; break;
            case 3: allowed_days = 7;  break;
        }
        printf("Enter number of books returned (1 to 5): ");
        while (scanf("%d", &books) != 1 || books < 1 || books > 5)
        {
            while (getchar() != '\n');
            printf("Invalid! Books must be between 1 and 5: ");
        }
        printf("Enter number of days the book was kept (1 to 365): ");
        while (scanf("%d", &days_kept) != 1 || days_kept < 1 || days_kept > 365)
        {
            while (getchar() != '\n');
            printf("Invalid! Days must be between 1 and 365: ");
        }
        printf("Enter price of one book in Rs (1 to 10000): ");
        while (scanf("%f", &price) != 1 || price < 1 || price > 10000)
        {
            while (getchar() != '\n');
            printf("Invalid! Price must be between 1 and 10000: ");
        }
        late_days = days_kept - allowed_days;

        fine_one = calculate_fine(late_days, price);
        total_fine = fine_one * books;

        if (category == 2)
        {
            concession = total_fine * 0.5;
        }

        final_amount = total_fine - concession;
        printf("\n------------- FINE RECEIPT -------------\n");
        if (category == 1)
            printf("Member type      : Student\n");
        else if (category == 2)
            printf("Member type      : Faculty\n");
        else
            printf("Member type      : Outsider\n");

        printf("Books returned   : %d\n", books);
        printf("Days kept        : %d\n", days_kept);
        printf("Days allowed     : %d\n", allowed_days);

        if (late_days <= 0)
        {
            printf("Late days        : 0\n");
            printf("Book returned on time. No fine!\n");
        }
        else
        {
            printf("Late days        : %d\n", late_days);
            printf("Fine per book    : Rs %.2f\n", fine_one);
            printf("Total fine       : Rs %.2f\n", total_fine);
            printf("Concession       : Rs %.2f\n", concession);
            printf("Amount to pay    : Rs %.2f\n", final_amount);
        }
        printf("----------------------------------------\n");

        printf("\nDo you want to calculate again? (y/n): ");
        scanf(" %c", &again);

    } while (again == 'y' || again == 'Y');

    printf("\nThank you!\n");
    return 0;
}
