/* ---------------------------------------------------------
   BANK MANAGEMENT SYSTEM - FINAL FULL WORKING VERSION
   FEATURES:
   ✔ Create Account
   ✔ Login with password
   ✔ Deposit Money
   ✔ Withdraw Money
   ✔ Money Transfer
   ✔ Transaction History
   ✔ Balance Stored in File (persistent)
   --------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define USER_FILE "users.dat"
#define TRANS_FILE "transactions.dat"

typedef struct {
    char username[50];
    char password[50];
    char fname[30];
    char lname[30];
    char fathname[30];
    char mothname[30];
    char address[100];
    char adharnum[25];
    char pnumber[20];
    char typeaccount[20];
    int date, month, year;
    double balance;
} User;

typedef struct {
    char id[32];
    char from[50];
    char to[50];
    double amount;
    long timestamp;
} Transaction;

/* Function Declarations */
void clear_stdin(void);
int username_exists(const char *username, User *out_user, long *pos_out);
int find_user(const char *username, User *out_user, long *pos_out);
int save_user(const User *u);
int update_user_at_pos(const User *u, long pos);

void create_account(void);
void login(void);
void user_menu(User current);

void show_account_info(const User *u);
void transfer_money(User *current, long current_pos);
void record_transaction(const char *from, const char *to, double amount);
void show_balance_and_history(const char *username);

void deposit_money(User *current, long current_pos);
void withdraw_money(User *current, long current_pos);

void press_enter_to_continue(void);


/* MAIN */
int main(void) {
    int choice;
    srand((unsigned int)time(NULL));

    while (1) {
        printf("\n===== BANK ACCOUNT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            printf("Invalid input.\n");
            continue;
        }
        clear_stdin();

        if (choice == 1) create_account();
        else if (choice == 2) login();
        else if (choice == 3) {
            printf("Exiting...\n");
            break;
        } else printf("Invalid choice!\n");
    }
    return 0;
}


/* Utility Functions */

void clear_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int username_exists(const char *username, User *out_user, long *pos_out) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) return 0;

    User u;
    long pos = 0;

    while (fread(&u, sizeof(User), 1, fp) == 1) {
        if (strcmp(u.username, username) == 0) {
            if (out_user) *out_user = u;
            if (pos_out) *pos_out = pos;
            fclose(fp);
            return 1;
        }
        pos += sizeof(User);
    }
    fclose(fp);
    return 0;
}

int find_user(const char *username, User *out_user, long *pos_out) {
    return username_exists(username, out_user, pos_out);
}

int save_user(const User *u) {
    FILE *fp = fopen(USER_FILE, "ab");
    if (!fp) return 0;
    fwrite(u, sizeof(User), 1, fp);
    fclose(fp);
    return 1;
}

int update_user_at_pos(const User *u, long pos) {
    FILE *fp = fopen(USER_FILE, "rb+");
    if (!fp) return 0;

    fseek(fp, pos, SEEK_SET);
    fwrite(u, sizeof(User), 1, fp);

    fclose(fp);
    return 1;
}


/* Create Account */
void create_account(void) {
    User u;
    memset(&u, 0, sizeof(u));
    char pass[50];

    printf("\n--- CREATE ACCOUNT ---\n");

    printf("First name: ");
    scanf("%29s", u.fname); clear_stdin();

    printf("Last name: ");
    scanf("%29s", u.lname); clear_stdin();

    printf("Father's name: ");
    scanf("%29s", u.fathname); clear_stdin();

    printf("Mother's name: ");
    scanf("%29s", u.mothname); clear_stdin();

    printf("Address: ");
    fgets(u.address, sizeof(u.address), stdin);
    u.address[strcspn(u.address, "\n")] = 0;

    printf("Account type: ");
    scanf("%19s", u.typeaccount); clear_stdin();

    printf("DOB (day month year): ");
    scanf("%d %d %d", &u.date, &u.month, &u.year); clear_stdin();

    printf("Aadhar number: ");
    scanf("%24s", u.adharnum); clear_stdin();

    printf("Phone number: ");
    scanf("%19s", u.pnumber); clear_stdin();

    printf("Choose username: ");
    scanf("%49s", u.username); clear_stdin();

    if (username_exists(u.username, NULL, NULL)) {
        printf("Username already exists. Try another.\n");
        return;
    }

    printf("Choose password: ");
    scanf("%49s", pass); clear_stdin();
    strcpy(u.password, pass);

    u.balance = 0.0;

    if (!save_user(&u)) {
        printf("Error saving account!\n");
        return;
    }

    printf("Account created successfully!\n");
    press_enter_to_continue();
}


/* Login */
void login(void) {
    char username[50], password[50];
    User u;
    long pos;

    printf("\n--- LOGIN ---\n");
    printf("Username: ");
    scanf("%49s", username); clear_stdin();

    printf("Password: ");
    scanf("%49s", password); clear_stdin();

    if (!find_user(username, &u, &pos)) {
        printf("User not found.\n");
        return;
    }

    if (strcmp(password, u.password) == 0) {
        printf("Login Successful!\n");
        press_enter_to_continue();
        user_menu(u);
    } else {
        printf("Incorrect password.\n");
    }
}


/* User Menu */
void user_menu(User current) {
    int ch;
    long pos;

    while (1) {
        find_user(current.username, &current, &pos);  

        printf("\n----- HOME (%s %s) -----\n", current.fname, current.lname);
        printf("1. View Account Info\n");
        printf("2. Transfer Money\n");
        printf("3. Deposit\n");
        printf("4. Withdraw\n");
        printf("5. Transaction History\n");
        printf("6. Logout\n");
        printf("Choice: ");
        scanf("%d", &ch); clear_stdin();

        if (ch == 1) show_account_info(&current);
        else if (ch == 2) transfer_money(&current, pos);
        else if (ch == 3) deposit_money(&current, pos);
        else if (ch == 4) withdraw_money(&current, pos);
        else if (ch == 5) show_balance_and_history(current.username);
        else if (ch == 6) break;
        else printf("Invalid choice!\n");
    }
}


/* VIEW ACCOUNT INFO */
void show_account_info(const User *u) {
    printf("\n===== ACCOUNT INFO =====\n");
    printf("Name: %s %s\n", u->fname, u->lname);
    printf("Father: %s\n", u->fathname);
    printf("Mother: %s\n", u->mothname);
    printf("Aadhar: %s\n", u->adharnum);
    printf("Phone: %s\n", u->pnumber);
    printf("DOB: %02d-%02d-%04d\n", u->date, u->month, u->year);
    printf("Address: %s\n", u->address);
    printf("Account Type: %s\n", u->typeaccount);
    printf("Username: %s\n", u->username);
    printf("Balance: %.2f\n", u->balance);
    press_enter_to_continue();
}


/* TRANSFER MONEY */
void transfer_money(User *current, long current_pos) {
    char to_user[50];
    double amount;

    printf("\n--- TRANSFER MONEY ---\n");

    printf("Your Balance: %.2f\n", current->balance);
    printf("Send to (username): ");
    scanf("%49s", to_user); clear_stdin();

    if (strcmp(to_user, current->username) == 0) {
        printf("Cannot transfer to yourself.\n");
        return;
    }

    User recv;
    long recv_pos;
    if (!find_user(to_user, &recv, &recv_pos)) {
        printf("User not found.\n");
        return;
    }

    printf("Amount: ");
    scanf("%lf", &amount); clear_stdin();

    if (amount <= 0 || amount > current->balance) {
        printf("Invalid or insufficient funds.\n");
        return;
    }

    current->balance -= amount;
    recv.balance += amount;

    update_user_at_pos(current, current_pos);
    update_user_at_pos(&recv, recv_pos);

    record_transaction(current->username, recv.username, amount);

    printf("Transfer Successful!\n");
    press_enter_to_continue();
}


/* RECORD TRANSACTION */
void record_transaction(const char *from, const char *to, double amount) {
    FILE *fp = fopen(TRANS_FILE, "ab");
    if (!fp) return;

    Transaction t;
    long ts = time(NULL);

    sprintf(t.id, "T%ld%d", ts, rand()%1000);
    strcpy(t.from, from);
    strcpy(t.to, to);
    t.amount = amount;
    t.timestamp = ts;

    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);
}


/* SHOW BALANCE + HISTORY */
void show_balance_and_history(const char *username) {
    User u;
    find_user(username, &u, NULL);

    printf("\n--- BALANCE & HISTORY ---\n");
    printf("Balance: %.2f\n", u.balance);

    FILE *fp = fopen(TRANS_FILE, "rb");
    if (!fp) {
        printf("No transactions found.\n");
        press_enter_to_continue();
        return;
    }

    Transaction t;
    int i = 1;

    printf("\nS.No  ID          FROM       TO        AMOUNT    TIME\n");

    while (fread(&t, sizeof(t), 1, fp) == 1) {
        if (strcmp(t.from, username)==0 || strcmp(t.to, username)==0) {
            char timebuf[50];
            struct tm *tm_data = localtime(&t.timestamp);
            strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M", tm_data);

            printf("%-5d %-10s %-10s %-10s %.2f   %s\n",
                   i++, t.id, t.from, t.to, t.amount, timebuf);
        }
    }

    fclose(fp);
    press_enter_to_continue();
}


/* DEPOSIT */
void deposit_money(User *current, long current_pos) {
    double amount;

    printf("\n--- DEPOSIT ---\n");
    printf("Amount: ");
    scanf("%lf", &amount); clear_stdin();

    if (amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }

    current->balance += amount;
    update_user_at_pos(current, current_pos);

    record_transaction("BANK", current->username, amount);

    printf("Deposit Successful! New Balance: %.2f\n", current->balance);
    press_enter_to_continue();
}


/* WITHDRAW */
void withdraw_money(User *current, long current_pos) {
    double amount;

    printf("\n--- WITHDRAW ---\n");
    printf("Your Balance: %.2f\n", current->balance);
    printf("Amount: ");
    scanf("%lf", &amount); clear_stdin();

    if (amount <= 0 || amount > current->balance) {
        printf("Invalid or insufficient balance.\n");
        return;
    }

    current->balance -= amount;
    update_user_at_pos(current, current_pos);

    record_transaction(current->username, "BANK", amount);

    printf("Withdrawal Successful! New Balance: %.2f\n", current->balance);
    press_enter_to_continue();
}


/* Helper Pause */
void press_enter_to_continue(void) {
    printf("\nPress Enter to continue...");
    getchar();
}
