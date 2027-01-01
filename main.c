#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int main()
{
    FILE *fp;
    char line[256];

    char item_id[32];
    char name[64];

    int quantity;
    int unit_price;
    int stock;

    long long item_total;
    long long invoice_total = 0;

    int accepted = 0;
    int rejected = 0;
    int line_number = 0;

    // Step 1: Open the input CSV file
    fp = fopen("practice-data.csv", "r");

    if (fp == NULL)
    {
        printf("Error: Cannot open practice-data.csv\n");
        printf("Please check whether the file exists.\n");
        return 1;
    }

    printf("============================================\n");
    printf("       SWYNEX INVENTORY BILLING SYSTEM\n");
    printf("============================================\n\n");

    printf("%-12s %-12s %8s %12s\n",
           "ITEM ID", "NAME", "QUANTITY", "ITEM TOTAL");

    printf("------------------------------------------------\n");

    // Step 2: Skip the CSV header
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        printf("Error: Input file is empty.\n");
        fclose(fp);
        return 1;
    }

    // Step 3: Read each record
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line_number++;

        // Ignore blank lines
        if (line[0] == '\n' || line[0] == '\r')
            continue;

        // Step 4: Extract the five CSV fields
        if (sscanf(line, "%31[^,],%63[^,],%d,%d,%d",
                   item_id, name, &quantity,
                   &unit_price, &stock) != 5)
        {
            printf("Invalid record at data row %d\n",
                   line_number);

            rejected++;
            continue;
        }

        // Step 5: Validate the record
        if (quantity <= 0 || unit_price < 0 || stock < 0)
        {
            printf("Rejected: %s - Invalid input values\n",
                   item_id);

            rejected++;
            continue;
        }

        if (quantity > stock)
        {
            printf("Rejected: %s - Insufficient stock "
                   "(Requested: %d, Available: %d)\n",
                   item_id, quantity, stock);

            rejected++;
            continue;
        }

        // Step 6: Calculate item total in integer cents
        item_total = (long long)quantity * unit_price;

        // Check invoice total for overflow
        if (item_total > LLONG_MAX - invoice_total)
        {
            printf("Rejected: %s - Invoice total overflow\n",
                   item_id);

            rejected++;
            continue;
        }

        invoice_total += item_total;
        accepted++;

        // Step 7: Display valid item
        printf("%-12s %-12s %8d %12lld\n",
               item_id, name, quantity, item_total);
    }

    // Step 8: Display final invoice
    printf("\n============================================\n");
    printf("              INVOICE SUMMARY\n");
    printf("============================================\n");

    printf("Accepted items : %d\n", accepted);
    printf("Rejected items : %d\n", rejected);

    printf("--------------------------------------------\n");

    printf("Invoice Total  : %lld cents\n", invoice_total);

    printf("============================================\n");

    // Step 9: Close the input file
    fclose(fp);

    return 0;
}
