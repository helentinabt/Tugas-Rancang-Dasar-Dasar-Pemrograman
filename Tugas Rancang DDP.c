#include <stdio.h>
#include <time.h>
#include <windows.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>

void gotoxy(int x, int y);
void delay(unsigned int mseconds);
void arrow(int nomorMenu, int nomorPanah);
void setYellowText();
void log_in(void);
void blinkText(const char *text);
void baju(void);
void sepatu(void);
void jaket(void);
void katalog(void);
void keranjang_belanja(void);
float hitungTotalPembayaran(void);
void pembayaran(void);
void addTransaction(char nm[], char nohp[], char kota[], float total);
void struk_belanja(char nm[], char nohp[], char almt[], float total_byr);
void histori_belanja(void);
void show_menu(void);

int attempts = 3;

struct Transaction {
    char nama[50];
    char nohp[15];
    char kota[50];
    float total;
};

struct Barang {
    char kode[3];
    char nabar[20];
    char sz[20];
    float hrg;
    int jmlh;
    int size;
};

struct Barang keranjang[10];
struct Barang online[10];
int totalItems = 0;
float ttl[10];

struct Transaction history[100];
int totalTransactions = 0;

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void delay(unsigned int mseconds) {
    clock_t goal = mseconds + clock();
    while (goal > clock());
}

void arrow(int nomorMenu, int nomorPanah){
    if (nomorMenu == nomorPanah)
        printf("==> ");
    else
        printf("  ");
}
void setYellowText() {
    printf("\033[1;33m");
}

void log_in () {
    system("color 8B");
    char username[20];
    char password[20];
    char correctUsername[] = "EGHEL";
    char correctPassword[] = "EGH1694";

    gotoxy(40,9);printf("<<<<<<< WELCOME PLEASE LOGIN FIRST >>>>>>>");
    gotoxy(45,10);printf("Masukkan username: ");
    scanf("%19s", username);

    gotoxy(45,11);printf("Masukkan password: ");
    int i = 0;
    char ch;
    while (1) {
        ch = getch();

        if (ch == 13)
            break;
        else if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < (int)sizeof(password) - 1) {
            password[i] = ch;
            i++;
            printf("*");
        }
    }
    password[i] = '\0';

    if (strcmp(username, correctUsername) == 0 && strcmp(password, correctPassword) == 0) {
        blinkText("LOGIN BERHASIL");
    } else {
        attempts--;
        if (attempts == 0) {
            gotoxy(45,15);printf("Kesempatan Anda Habis, bye-bye!!");
            exit(0);
        } else {
            gotoxy(45,15);printf("Login gagal. Sisa percobaan: %d\n", attempts);
            getch();
            system("cls");
            log_in();
        }
    }
}

void blinkText(const char *text) {
    int i;
    for (i = 0; i < 3; ++i) {
        gotoxy(50, 14);
        printf("\033[5;86m%s\033[0m", text);
        fflush(stdout);
        delay(500);
        fflush(stdout);
        delay(500);
    }
}

void baju(){
    struct Barang online_local[10];
    int a,n;

    gotoxy(44, 1); printf("   /\\_/\\ \n"); gotoxy(55, 1);printf("|---        /\\      ----|  |     | ");
    gotoxy(44, 2); printf("  (     ) \n");  gotoxy(55, 2);printf("|   |      /  \\         |  |     | ");
    gotoxy(44, 3); printf("  /     \\ \n"); gotoxy(55, 3);printf("|---      /----\\        |  |     | ");
    gotoxy(44, 4); printf(" /       \\ \n");gotoxy(55, 4);printf("|   |    /      \\   |   |  |     | ");
    gotoxy(44, 5); printf(" --------- \n"); gotoxy(55, 5);printf("|___    /        \\  |___|  |_____| ");

    system("color B");
    gotoxy(33,9) ;printf("====================================================================");
    gotoxy(33,10) ;printf("|                        Daftar Harga BAJU                         |");
    gotoxy(33,11) ;printf("====================================================================");
    gotoxy(33,12) ;printf("| Kd |      Model    |       Size        | Stock Ready |   Harga   |");
    gotoxy(33,13) ;printf("--------------------------------------------------------------------");
    gotoxy(33,14);printf("| 01 |    Tunik      |       M,L,XL      |      12     | Rp.150000 |");
    gotoxy(33,15);printf("| 02 |    Blous      |       M,L,XL      |      10     | Rp.95000  |");
    gotoxy(33,17);printf("| 03 |    Syar'i     | ALL SIZE FIT TO L |      15     | Rp.250000 |");
    gotoxy(33,18);printf("| 04 |    Jamsuit    | ALL SIZE FIT TO L |      15     | Rp.200000 |");
    gotoxy(33,19);printf("====================================================================");
    gotoxy(33,20); printf("                 MINIMAL PEMBELIAN HARUS 1 ITEM YA !! \n\n          ");

    gotoxy(33, 22); printf("Masukkan Berapa banyak anda ingin membeli baju :");
    if (scanf("%d",&n) != 1 || n <= 0) {
        printf("Input tidak valid. Kembali ke katalog.\n");
        fflush(stdin);
        system("pause");
        return;
    }

    for(a=0; a < n; a++){
            if (totalItems >= 10) {
                printf("Keranjang penuh (maks 10 item). Tidak bisa menambah lagi.\n");
                system("pause");
                break;
            }
            gotoxy(8, 23 + a * 7);printf("Barang ke - %d\n", a + 1);
            printf("Kode       : ");
            scanf("%2s", online_local[a].kode);

            if (strcmp(online_local[a].kode, "01") == 0)
                online_local[a].hrg = 150000;
            else if (strcmp(online_local[a].kode, "02") == 0)
                online_local[a].hrg = 95000;
            else if (strcmp(online_local[a].kode, "03") == 0)
                online_local[a].hrg = 250000;
            else if (strcmp(online_local[a].kode, "04") == 0)
                online_local[a].hrg = 200000;
            else
                online_local[a].hrg = 0;

            printf("Model      : ");
            scanf("%19s", online_local[a].nabar);

            printf("Harga      : Rp. %.2f\n", online_local[a].hrg);

            printf("Size       : ");
            scanf("%19s", online_local[a].sz);

            printf("Jumlah Beli: ");
            if (scanf("%d", &online_local[a].jmlh) != 1 || online_local[a].jmlh <= 0) {
                printf("Jumlah tidak valid, batal menambah item ini.\n");
                fflush(stdin);
                continue;
            }

            keranjang[totalItems] = online_local[a];
            totalItems++;
    }
    system("pause");
}


void sepatu(){
    struct Barang online_local[10];
    int n,a;

    gotoxy(36, 1); printf("     ___  \n");gotoxy(52, 1);printf("|----  |----  |----|      /\\     -----  |    |");
    gotoxy(36, 2); printf("    /   | \n");gotoxy(52, 2);printf("|      |      |    |     /  \\      |    |    |");
    gotoxy(36, 3); printf("   / /| | \n");gotoxy(52, 3);printf("|----| |----  |----|    /----\\     |    |    |");
    gotoxy(36, 4); printf(" _/ / | | \n");gotoxy(52, 4);printf("     | |      |        /      \\    |    |    |");
    gotoxy(36, 5); printf("|__/  |_| \n");gotoxy(52, 5);printf("|----| |----  |       /        \\   |    |____|");

    gotoxy(33,9) ;printf("====================================================================");
    gotoxy(33,10) ;printf("|                       Daftar Harga SEPATU                        |");
    gotoxy(33,11) ;printf("====================================================================");
    gotoxy(33,12) ;printf("| Kd |      Model    |       Size        | Stock Ready |   Harga   |");
    gotoxy(33,13) ;printf("--------------------------------------------------------------------");
    gotoxy(33,14);printf("| 01 |     Nike      |   36,37,38,39,40  |      12     | Rp.150000 |");
    gotoxy(33,15);printf("| 02 |     Vans      |   36,37,38,39,40  |      10     | Rp.165000 |");
    gotoxy(33,16);printf("| 03 |    Adidas     |   36,37,38,39,40  |      15     | Rp.200000 |");
    gotoxy(33,17);printf("| 04 |     Wakai     |   36,37,38,39,40  |      15     | Rp.350000 |");
    gotoxy(33,18);printf("====================================================================");
    gotoxy(33,19);printf("                 MINIMAL PEMBELIAN HARUS 1 ITEM YA !!    \n\n       ");

    gotoxy(33, 21); printf("Masukkan Berapa banyak anda ingin membeli Sepatu :");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Input tidak valid. Kembali ke katalog.\n");
        fflush(stdin);
        system("pause");
        return;
    }
    for(a=0; a < n; a++){
            if (totalItems >= 10) {
                printf("Keranjang penuh (maks 10 item). Tidak bisa menambah lagi.\n");
                system("pause");
                break;
            }
            gotoxy(8, 22 + a * 7);printf("Barang ke - %d\n", a + 1);
            printf("Kode       : ");
            scanf("%2s", online_local[a].kode);

            if (strcmp(online_local[a].kode, "01") == 0)
                online_local[a].hrg = 150000;
            else if (strcmp(online_local[a].kode, "02") == 0)
                online_local[a].hrg = 165000;
            else if (strcmp(online_local[a].kode, "03") == 0)
                online_local[a].hrg = 200000;
            else if (strcmp(online_local[a].kode, "04") == 0)
                online_local[a].hrg = 350000;
            else
                online_local[a].hrg = 0;

            printf("Model      : ");
            scanf("%19s", online_local[a].nabar);

            printf("Harga      : Rp. %.2f\n", online_local[a].hrg);

            printf("Size       : ");
            scanf("%19s", online_local[a].sz);

            printf("Jumlah Beli: ");
            if (scanf("%d", &online_local[a].jmlh) != 1 || online_local[a].jmlh <= 0) {
                printf("Jumlah tidak valid, batal menambah item ini.\n");
                fflush(stdin);
                continue;
            }

            keranjang[totalItems] = online_local[a];
            totalItems++;
        }
       system("pause");
}

void jaket(){
    struct Barang online_local[10];
    int n,a;

   gotoxy(44, 1); printf("   /\\__/\\ \n");  gotoxy(60, 1);printf("----|     /\\     | /  |----  -----");
    gotoxy(44, 2); printf("  //|  |\\\\ \n"); gotoxy(60, 2);printf("    |    /  \\    |/   |        |  ");
    gotoxy(44, 3); printf(" // |  | \\\\ \n");gotoxy(60, 3);printf("    |   /----\\   |\\   |----    |  ");
    gotoxy(44, 4); printf(" -  |  |  -   \n");gotoxy(60, 4);printf("    |  /      \\  | \\  |        |  ");
    gotoxy(44, 5); printf("    ----   \n");   gotoxy(60, 5);printf("|___| /        \\ |  \\ |----    |  ");

    gotoxy(33,9) ;printf("====================================================================");
    gotoxy(33,10) ;printf("|                       Daftar Harga JAKET                         |");
    gotoxy(33,11) ;printf("====================================================================");
    gotoxy(33,12) ;printf("| No |      Model    |       Size        | Stock Ready |   Harga   |");
    gotoxy(33,13) ;printf("--------------------------------------------------------------------");
    gotoxy(33,14);printf("| 01 |    Sweater    |       M,L,XL      |      10     | Rp.175000 |");
    gotoxy(33,15);printf("| 02 |    Hoodie     |       M,L,XL      |      10     | Rp.165000 |");
    gotoxy(33,16);printf("| 03 |    Boomber    |       M,L,XL      |      12     | Rp.215000 |");
    gotoxy(33,17);printf("====================================================================");
    gotoxy(33,18);printf("                 MINIMAL PEMBELIAN HARUS 1 ITEM YA !! \n\n          ");

    gotoxy(33, 20); printf("Masukkan Berapa banyak anda ingin membeli Jaket: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Input tidak valid. Kembali ke katalog.\n");
        fflush(stdin);
        system("pause");
        return;
    }
    for(a=0; a < n; a++){
            if (totalItems >= 10) {
                printf("Keranjang penuh (maks 10 item). Tidak bisa menambah lagi.\n");
                system("pause");
                break;
            }
            gotoxy(8, 21 + a * 7);printf("Barang ke - %d\n", a + 1);
            printf("Kode       : ");
            scanf("%2s", online_local[a].kode);

            if (strcmp(online_local[a].kode, "01") == 0)
                online_local[a].hrg = 175000;
            else if (strcmp(online_local[a].kode, "02") == 0)
                online_local[a].hrg = 165000;
            else if (strcmp(online_local[a].kode, "03") == 0)
                online_local[a].hrg = 215000;
            else
                online_local[a].hrg = 0;

            printf("Model      : ");
            scanf("%19s", online_local[a].nabar);

            printf("Harga      : Rp. %.2f\n", online_local[a].hrg);

            printf("Size       : ");
            scanf("%19s", online_local[a].sz);

            printf("Jumlah Beli: ");
            if (scanf("%d", &online_local[a].jmlh) != 1 || online_local[a].jmlh <= 0) {
                printf("Jumlah tidak valid, batal menambah item ini.\n");
                fflush(stdin);
                continue;
            }

            keranjang[totalItems] = online_local[a];
            totalItems++;
        }
        system("pause");
}

void katalog(){
    int nomorPanah;
    int key;
    key = 1;
    nomorPanah = 1;
    system("cls");
    while (key != 13) {
            system("cls");
            gotoxy(55,14);
            arrow(1, nomorPanah);
            printf("1. Baju\n");
            gotoxy(55,15);
            arrow(2, nomorPanah);
            printf("2. Sepatu\n");
            gotoxy(55,16);
            arrow(3, nomorPanah);
            printf("3. Jaket\n");
            gotoxy(55,17);
            arrow(4, nomorPanah);
            printf("4. Balik Ke Menu\n");
            key=getch();

            if (key == 13) {
            switch (nomorPanah) {
                case 1:
                    system("cls");
                    printf("Baju\n ");
                    baju();
                    break;
                case 2:
                    system("cls");
                    printf("Sepatu\n");
                    sepatu();
                    break;
                case 3:
                    system("cls");
                    printf("Jaket\n");
                    jaket();
                    break;
                case 4:
                    show_menu();
                    break;
                default:
                    printf("Pilihan yang anda pilih tidak ada, mohon dipilih kembali\n");
                    break;
            }
        } else if (key == 80) {
            nomorPanah++;
            if (nomorPanah > 4)
                nomorPanah = 1;
        } else if (key == 72) {
            nomorPanah--;
            if (nomorPanah < 1)
                nomorPanah = 4;
        }
    }
}

void keranjang_belanja() {
    int i;
    float totalCost = 0.0f;

    printf("==============================================\n");
    printf("|          KERANJANG BELANJA ANDA           |\n");
    printf("==============================================\n");

    if (totalItems == 0) {
        printf("Keranjang kosong.\n");
    }

    for (i = 0; i < totalItems; i++) {
        printf("Barang ke - %d\n", i + 1);
        printf("Kode       : %s\n", keranjang[i].kode);
        printf("Model      : %s\n", keranjang[i].nabar);
        printf("Size       : %s\n", keranjang[i].sz);
        printf("Harga      : Rp. %.2f\n", keranjang[i].hrg);
        printf("Jumlah Beli: %d\n", keranjang[i].jmlh);
        printf("----------------------------------------------\n");

        totalCost += keranjang[i].hrg * keranjang[i].jmlh;
    }

    printf("Total Belanja: Rp. %.2f\n", totalCost);

    printf("\nTekan Enter untuk kembali ke menu...");
    while (getch() != 13);

    system("cls");
}

float hitungTotalPembayaran() {
    float total = 0;

    for (int i = 0; i < totalItems; i++) {
        total += keranjang[i].hrg * keranjang[i].jmlh;
    }

    return total;
}

void pembayaran(){
    system("cls");

    if (totalItems == 0) {
        printf("Tidak ada barang di keranjang. Silakan tambah barang terlebih dahulu.\n");
        system("pause");
        return;
    }

    gotoxy(33, 3);
    printf("Daftar Belanja Anda :");
    gotoxy(33, 5);
    printf("================================================================");
    gotoxy(33, 6);
    printf("|No|   Model   |  Size  |   Harga   | Jumlah Beli |   Total    |");

    int a;
    float total_byr = 0;

    for (a = 0; a < totalItems; a++) {
        gotoxy(33, 7 + a);
        printf("|");
        gotoxy(34, 7 + a);
        printf("%d", a + 1);
        gotoxy(36, 7 + a);
        printf("|");
        gotoxy(40, 7 + a);
        printf("%s", keranjang[a].nabar);
        gotoxy(48, 7 + a);
        printf("|");
        gotoxy(52, 7 + a);
        printf("%s", keranjang[a].sz);
        gotoxy(57, 7 + a);
        printf("|");
        gotoxy(59, 7 + a);
        printf("%.2f", keranjang[a].hrg);
        gotoxy(69, 7 + a);
        printf("|");
        gotoxy(76, 7 + a);
        printf("%d", keranjang[a].jmlh);
        gotoxy(83, 7 + a);
        printf("|");
        ttl[a] = keranjang[a].jmlh * keranjang[a].hrg;
        gotoxy(85, 7 + a);
        printf("%.2f", ttl[a]);
        gotoxy(96, 7 + a);
        printf("|");
        total_byr += ttl[a];
    }

    printf("\n");
    gotoxy(33, 8 + a);printf("================================================================\n");

    char nm[50], nohp[15], kota[50];
    int ongkir = 15000;

    gotoxy(4, 11 + a);
    printf("Masukkan Data diri anda sebelum transaksi ");

    gotoxy(4, 12 + a);
    printf("Nama          : ");
    scanf("%49s", nm);
    gotoxy(4, 13 + a);
    printf("No Hp         : ");
    scanf("%14s", nohp);
    gotoxy(4, 14 + a);
    printf("Alamat Tujuan : ");
    scanf("%49s", kota);
    gotoxy(4, 15 + a);
    printf("Ongkos Kirim :Rp. %d\n", ongkir);
    total_byr += ongkir;
    gotoxy(4, 17 + a);
    printf("Jadi Total Belanja keseluruhan :Rp. %.2f\n\n", total_byr);

    gotoxy(4, 19 + a); printf("Layanan Transfer\n");
    gotoxy(4, 20 + a); printf("1. BRI\n");
    gotoxy(4, 21 + a); printf("2. BNI\n");
    gotoxy(4, 22 + a); printf("3. Mandiri\n");

    int pilih;
    int valid_data = 1;
    gotoxy(4, 23 + a); printf("Transfer Melalui ? ");
    if (scanf("%d", &pilih) != 1) {
        valid_data = 0;
    } else {
        if (pilih == 1) {
            gotoxy(4, 24 + a); printf("No.Rekening : 41352443656\n");
        } else if (pilih == 2) {
            gotoxy(4, 24 + a); printf("No.Rekening : 35154656565\n");
        } else if (pilih == 3) {
            gotoxy(4, 24 + a); printf("No.Rekening : 12314235435\n");
        } else {
            valid_data = 0;
            gotoxy(4, 25 + a); printf("Data Salah !\n");
        }
    }

    if (valid_data) {
        gotoxy(37, 27 + a);printf("\t\t Pengiriman dilakukan setelah anda transfer\n");
        gotoxy(37, 28 + a);printf("\t\t     **Barang Yang Sudah Dibeli**\n");
        gotoxy(37, 29 + a);printf("\t\t      *Tidak Dapat Dikembalikan*\n");

        addTransaction(nm, nohp, kota, total_byr);
        struk_belanja(nm, nohp, kota, total_byr);

        totalItems = 0;
        memset(keranjang, 0, sizeof(keranjang));
    } else {
        printf("Pembayaran dibatalkan karena data tidak valid.\n");
    }
    system("pause");
}

void addTransaction(char nm[], char nohp[], char kota[], float total) {
    if (totalTransactions >= 100) {
        printf("History penuh, tidak bisa menyimpan transaksi baru.\n");
        return;
    }
    struct Transaction newTransaction;
    strncpy(newTransaction.nama, nm, sizeof(newTransaction.nama)-1); newTransaction.nama[sizeof(newTransaction.nama)-1]=0;
    strncpy(newTransaction.nohp, nohp, sizeof(newTransaction.nohp)-1); newTransaction.nohp[sizeof(newTransaction.nohp)-1]=0;
    strncpy(newTransaction.kota, kota, sizeof(newTransaction.kota)-1); newTransaction.kota[sizeof(newTransaction.kota)-1]=0;
    newTransaction.total = total;
    history[totalTransactions++] = newTransaction;
}

void struk_belanja(char nm[], char nohp[], char almt[], float total_byr) {

    printf("==============================================\n");
    printf("|             STRUK BELANJA ANDA             |\n");
    printf("==============================================\n");
    printf("Nama         : %s\n", nm);
    printf("No. HP       : %s\n", nohp);
    printf("Alamat       : %s\n", almt);
    printf("Total Belanja: Rp. %.2f\n", total_byr);
    printf("==============================================\n");

    printf("\nTerima kasih telah berbelanja! Tekan Enter untuk kembali ke menu...");
    while (getch() != 13);
    system("cls");
}

void histori_belanja(){
    printf("\nHistori Transaksi:\n");
    printf("=============================================================\n");
    printf("|No|    Nama    |   No HP   |    Kota    |   Total Belanja   |\n");
    printf("=============================================================\n");

    if (totalTransactions == 0) {
        printf("|               Belum ada transaksi                   |\n");
    } else {
        for (int i = 0; i < totalTransactions; i++) {
            printf("|%2d | %-10s | %-10s | %-10s | Rp. %.2f |\n", i + 1,
                history[i].nama, history[i].nohp, history[i].kota, history[i].total);
        }
    }
    printf("=============================================================\n");
}

void show_menu(){
    setYellowText();
    system("cls");
    int m;
    for (m = 1; m < 30; m++) {
    delay(150);
    gotoxy(m - 1, 5);
    printf(" ");
    gotoxy(m, 15);
    printf(" SELAMAT DATANG DI PROGRAM APLIKASI ONLINE ");
    }

    do{
    system("cls");
    gotoxy(45, 1); printf("=========================================\n");
    gotoxy(45, 2); printf("    ```````      EGHA SHOP   ````````\n");
    gotoxy(45, 3); printf("....         Helen (672023197)       ....\n");
    gotoxy(45, 4); printf("....         Giska (672023205)       ....\n");
    gotoxy(45, 5); printf("....         Elsha (672023208)       ....\n");
    gotoxy(45, 6); printf("=========================================\n");

    gotoxy(40, 8); printf("=====================================================\n");
    gotoxy(40, 9); printf("|                  PROJECT AKHIR                    |\n");
    gotoxy(40, 10); printf("|                DASAR PEMOGRAMAN                   |\n");
    gotoxy(40, 11); printf("|             SISTEM PENJUALAN ONLINE               |\n");
    gotoxy(40, 12); printf("=====================================================");

    int nomorPanah;
    int key;
    key = 1;
    nomorPanah = 1;

    gotoxy(40, 14); printf("\t        Welcome to my Online Shop \n");
    gotoxy(40, 15); printf("\t          Let's Shopping girl's   \n");
    gotoxy(40, 16); printf("\t   Pembelian bisa dalam dan luar kota \n");
    gotoxy(42, 27); printf("Untuk melanjutkan klik spasi atau enter satu kali !");
    getch();

         while (key != 13) {
            system("cls");
            gotoxy(48, 12);
            printf("============================================\n ");
            gotoxy(48, 13);
            arrow(1, nomorPanah);
            printf("           1. Katalog                       \n ");
            gotoxy(48, 14);
            arrow(2, nomorPanah);
            printf("           2. Keranjang Belanja             \n ");
            gotoxy(48, 15);
            arrow(3, nomorPanah);
            printf("           3. Pembayaran                    \n ");
            gotoxy(48, 16);
            arrow(4, nomorPanah);
            printf("           4. Histori Belanja               \n ");
            gotoxy(48, 17);
            arrow(5, nomorPanah);
            printf("           5. Keluar                        \n ");
            gotoxy(48, 18);
            printf("============================================\n ");
            key=getch();


        if (key == 13) {
            switch (nomorPanah) {
                case 1:
                system("cls");
                katalog();
                break;
                case 2:
                    system("cls");
                    keranjang_belanja();
                    break;
                case 3:
                    system("cls");
                    pembayaran();
                    break;
                case 4:
                    system("cls");
                    histori_belanja();
                    system("pause");
                    break;
                case 5:
                    exit(0);
                    break;
                default:
                    printf("Pilihan yang anda pilih tidak ada, mohon dipilih kembali\n");
                    break;
            }
        } else if (key == 80) {
            nomorPanah++;
            if (nomorPanah > 5)
                nomorPanah = 1;
        } else if (key == 72) {
            nomorPanah--;
            if (nomorPanah < 1)
                nomorPanah = 5;
            }
        }
    } while(1);
}

int main(){
    log_in();
    show_menu();
    return 0;
}
