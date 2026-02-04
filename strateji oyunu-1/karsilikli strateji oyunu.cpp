#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <ctype.h>

// 9x9 boyutunda oyun tahtasý matrisi
char matris[9][9];

// Konsol renk ayarlama fonksiyonu
// background: Arka plan rengi (0-15)
// text: Yazý rengi (0-15)
void setColor(int background, int text) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (background << 4) | text);
}

// Oyun tahtasýný baþlatan ve taþlarý rastgele yerleþtiren fonksiyon
int baslangic() {
    int n = 9;
    int i, j, dizi[8], dizi2[8]; // dizi: 1. oyuncunun taþlarýnýn konumlarý, dizi2: 2. oyuncunun taþlarýnýn konumlarý
    
    // Matrisi boþ karakterlerle doldur
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) matris[i][j] = ' ';
    }
    
    // Sütun baþlýklarýný (A-H) ve satýr numaralarýný (1-8) yerleþtir
    for (i = 1; i < n; i++) {
        matris[0][i] = (char)(64 + i); // A, B, C, D, E, F, G, H
        matris[i][0] = i + '0';         // 1, 2, 3, 4, 5, 6, 7, 8
    }
    
    // 1. oyuncunun 8 taþýný rastgele yerleþtir
    for (i = 0; i < 8; i++) {
        int kontrol = 1;
        while (kontrol == 1) {
            kontrol = 0;
            int sayi = rand() % 71 + 11; // 11-81 arasý rastgele sayý üret
            int satir = sayi / 10;       // Satýr koordinatý
            int sutun = sayi % 10;       // Sütun koordinatý
            
            // Geçersiz konum kontrolü (sýnýr dýþý veya dolu kare)
            if (sutun == 0 || sutun == 9 || satir >= 9 || matris[satir][sutun] != ' ') {
                kontrol = 1;
            } else {
                // Ayný konumun daha önce kullanýlýp kullanýlmadýðýný kontrol et
                for (int a = 0; a < i; a++) {
                    if (dizi[a] == sayi) kontrol = 1;
                }
            }

            // Uygun konum bulunursa taþý yerleþtir
            if (kontrol == 0) {
                matris[satir][sutun] = '1';
                dizi[i] = sayi;
            }
        }
    }
    
    // 2. oyuncunun 8 taþýný rastgele yerleþtir
    for (i = 0; i < 8; i++) {
        int kontrol = 1;
        while (kontrol == 1) {
            kontrol = 0;
            int sayi2 = rand() % 71 + 11;
            int satir2 = sayi2 / 10;
            int sutun2 = sayi2 % 10;
            
            // Geçersiz konum kontrolü
            if (sutun2 == 0 || sutun2 == 9 || satir2 >= 9 || matris[satir2][sutun2] != ' ') {
                kontrol = 1;
            } else {
                // 1. oyuncunun taþlarýndan 2 kare çapraz uzaklýkta olmamalý (yeme mesafesi)
                for (int a = 0; a < 8; a++) {
                    int s1_sat = dizi[a] / 10;
                    int s1_sut = dizi[a] % 10;
                    int sat_fark = abs(s1_sat - satir2);
                    int sut_fark = abs(s1_sut - sutun2);

                    // 2x2 çapraz mesafe veya ayný konum kontrolü
                    if ((sat_fark == 2 && sut_fark == 2) || (sayi2 == dizi[a])) {
                        kontrol = 1;
                        break;
                    }
                }
            }
            
            // Uygun konum bulunursa taþý yerleþtir
            if (kontrol == 0) {
                matris[satir2][sutun2] = '2';
                dizi2[i] = sayi2;
            }
        }
    }
    
    // Oyun tahtasýný renkli olarak ekrana yazdýr
    for (i = 0; i < n; i++) {
        printf("________________________________________\n");
        for (j = 0; j < n; j++) {
            // Baþlýk satýrý ve sütunu için gri arka plan
            if (i == 0 || j == 0) {
                setColor(7, 0); // Gri arka plan, siyah yazý
                printf("| %c ", matris[i][j]);
            }
            // '1' taþlarý için yeþil arka plan (1. oyuncu)
            else if (matris[i][j] == '1') {
                setColor(2, 15); // Yeþil arka plan, beyaz yazý
                printf("| %c ", matris[i][j]);
            }
            // '2' taþlarý için mavi arka plan (2. oyuncu)
            else if (matris[i][j] == '2') {
                setColor(1, 15); // Mavi arka plan, beyaz yazý
                printf("| %c ", matris[i][j]);
            }
            // Boþ kareler için sarý arka plan
            else {
                setColor(14, 0); // Sarý arka plan, siyah yazý
                printf("| %c ", matris[i][j]);
            }
            setColor(0, 7); // Normal renge dön
        }
        printf("|\n");
    }
    setColor(0, 7); // Normal renge dön
}

// Oyun tahtasýný renkli olarak tekrar yazdýran fonksiyon (hamle sonrasý güncelleme için)
int yazdirma()
{
    int i, j, n = 9;
    for (i = 0; i < n; i++) {
        printf("_____________________________________\n");
        for (j = 0; j < n; j++) {
            // Baþlýk satýrý ve sütunu için gri arka plan
            if (i == 0 || j == 0) {
                setColor(7, 0);
                printf("| %c ", matris[i][j]);
            }
            // '1' taþlarý için yeþil arka plan
            else if (matris[i][j] == '1') {
                setColor(2, 15);
                printf("| %c ", matris[i][j]);
            }
            // '2' taþlarý için mavi arka plan
            else if (matris[i][j] == '2') {
                setColor(1, 15);
                printf("| %c ", matris[i][j]);
            }
            // Boþ kareler için sarý arka plan
            else {
                setColor(14, 0);
                printf("| %c ", matris[i][j]);
            }
            setColor(0, 7);
        }
        printf("|\n");
    }
    setColor(0, 7);
}

// Global deðiþkenler
int sutuntas, satirtas, sutunhamle, satirhamle; // Seçilen taþ ve hamle koordinatlarý
int dx[6] = {1, -1, -1, 1, -1, 1};  // Normal hamle için sütun yönleri
int dy[6] = {0, 0, 1, 1, -1, -1};   // Normal hamle için satýr yönleri
int yemey[4] = {2, 2, -2, -2};      // Taþ yeme hamlesi için satýr yönleri (2 kare)
int yemex[4] = {2, -2, 2, -2};      // Taþ yeme hamlesi için sütun yönleri (2 kare)
char oyuncuhamle[5];                // Oyuncunun hamle giriþi
int kullanici1 = 0;                 // 1. oyuncunun hamle geçerlilik durumu
int kullanici2 = 0;                 // 2. oyuncunun hamle geçerlilik durumu
int kazanankullanici1 = 1;          // 1. oyuncunun oyunda kalma durumu
int kazanankullanici2 = 1;          // 2. oyuncunun oyunda kalma durumu

// Ana hamle fonksiyonu - oyunun akýþýný yönetir
int hamle()
{
    int i, j;
    
    // Her iki oyuncunun da taþý olduðu sürece oyun devam eder
    while (kazanankullanici1 == 1 && kazanankullanici2 == 1)
    {
        // Oyun durumunu kontrol et
        kazanankullanici1 = 0;
        kazanankullanici2 = 0;
        
        // Tahtada kalan taþlarý say
        for (i = 0; i < 9; i++)
        {
            for (j = 1; j < 9; j++)
            {
                if (matris[i][j] == '1') kazanankullanici1 = 1;
                if (matris[i][j] == '2') kazanankullanici2 = 1;
            }
        }
        
        // Kazanan kontrolü
        if (kazanankullanici1 == 0)
        {
            setColor(0, 12);
            printf("\n\nMAC BITMISTIR! KAZANAN 2. KULLANICI\n");
            setColor(0, 7);
            break;
        }
        if (kazanankullanici2 == 0)
        {
            setColor(0, 10);
            printf("\n\nMAC BITMISTIR! KAZANAN 1. KULLANICI\n");
            setColor(0, 7);
            break;
        }
        if (kazanankullanici1 == 1)
        {
            setColor(0, 11);
            printf("\n\nMAC DEVAM EDIYOR");
            setColor(0, 7);
        }
        
        // 1. OYUNCUNUN HAMLE SIRASI
        char oyuncu[5];
        
        // 1. oyuncu taþýný seçer
        do
        {
            setColor(0, 10);
            printf("\n\n1. kullanici hamle yapacagi tasi secsin (Ornek: A1): ");
            setColor(0, 7);
            scanf("%s", &oyuncu);

            sutuntas = toupper(int(oyuncu[0])) - 64; // Harf koordinatýný sayýya çevir (A=1, B=2, ...)
            satirtas = oyuncu[1] - '0';               // Rakam koordinatýný al
            
            // Seçilen taþ 1. oyuncuya ait mi kontrol et
            if (matris[satirtas][sutuntas] == '1')
                break;
            
            setColor(0, 12);
            printf("Hatali giris! Lutfen tekrar deneyin.");
            setColor(0, 7);
        } while (matris[satirtas][sutuntas] != '1');
        
        // 1. oyuncu hamle yapacaðý kareyi seçer
        do
        {
            kullanici1 = 0;
            setColor(0, 10);
            printf("\n\n1. kullanici hamle yapacagi kare secsin (Ornek: A1): ");
            setColor(0, 7);
            scanf("%s", &oyuncuhamle);
            sutunhamle = toupper(int(oyuncuhamle[0])) - 64;
            satirhamle = oyuncuhamle[1] - '0';
            
            // '0' giriþi ile taþ seçimini deðiþtirme imkaný
            if(oyuncuhamle[0]=='0')
            {
                do
                {
                    setColor(0, 10);
                    printf("\n\n1. kullanici hamle yapacagi tasi secsin (Ornek: A1): ");
                    setColor(0, 7);
                    scanf("%s", &oyuncu);

                    sutuntas = toupper(int(oyuncu[0])) - 64;
                    satirtas = oyuncu[1] - '0';
                    if (matris[satirtas][sutuntas] == '1')
                        break;
                    setColor(0, 12);
                    printf("Hatali giris! Lutfen tekrar deneyin.");
                    setColor(0, 7);
                } while (matris[satirtas][sutuntas] != '1');
            }

            // Taþ yeme hamlesi kontrolü (2 kare çapraz)
            for (int j = 0; j < 4; j++)
            {
                if (satirtas + yemey[j] == satirhamle && sutuntas + yemex[j] == sutunhamle && matris[satirhamle][sutunhamle] == '2')
                {
                    matris[satirhamle][sutunhamle] = '1'; // Rakip taþýný ye
                    matris[satirtas][sutuntas] = ' ';     // Eski konumu boþalt
                    system("cls");
                    yazdirma();
                    setColor(0, 14);
                    printf("\n\n1. KULLANICI TAS YEDI !!!");
                    setColor(0, 7);
                    kullanici1 = 1;
                }
            }
            
            // Normal hamle kontrolü (1 kare)
            for (int i = 0; i < 6; i++)
            {
                if (satirtas + dy[i] == satirhamle && sutuntas + dx[i] == sutunhamle && matris[satirhamle][sutunhamle] == ' ')
                {
                    matris[satirhamle][sutunhamle] = '1'; // Taþý yeni konuma taþý
                    matris[satirtas][sutuntas] = ' ';     // Eski konumu boþalt
                    system("cls");
                    yazdirma();
                    kullanici1 = 1;
                }
            }
        } while (kullanici1 == 0); // Geçerli hamle yapýlana kadar devam et
        
        // 2. OYUNCUNUN HAMLE SIRASI
        int d2x[6] = {1, -1, -1, 1, -1, 1};  // 2. oyuncu için sütun yönleri
        int d2y[6] = {0, 0, 1, 1, -1, -1};   // 2. oyuncu için satýr yönleri
        
        while (kullanici1 == 1)
        {
            // 2. oyuncu taþýný seçer
            do
            {
                kullanici1 = 0;
                kullanici2 = 0;
                setColor(0, 9);
                printf("\n\n2. kullanici hamle yapacagi tasi secsin (Ornek: A1): ");
                setColor(0, 7);
                scanf("%s", &oyuncu);
                sutuntas = toupper(int(oyuncu[0])) - 64;
                satirtas = oyuncu[1] - '0';
                
                if (matris[satirtas][sutuntas] == '2')
                    break;
                    
                setColor(0, 12);
                printf("Hatali giris! Lutfen tekrar deneyin.");
                setColor(0, 7);
            } while (matris[satirtas][sutuntas] != '2');
            
            // 2. oyuncu hamle yapacaðý kareyi seçer
            do
            {
                kullanici2=0;
                kullanici1 = 0;
                setColor(0, 9);
                printf("\n\n2. kullanici hamle yapacagi kare secsin (Ornek: A1): ");
                setColor(0, 7);
                scanf("%s", &oyuncuhamle);
                sutunhamle = toupper(int(oyuncuhamle[0])) - 64;
                satirhamle = oyuncuhamle[1] - '0';
                
                // '0' giriþi ile taþ seçimini deðiþtirme imkaný
                if(oyuncuhamle[0]=='0')
                {
                    do
                    {
                        setColor(0, 10);
                        printf("\n\n2. kullanici hamle yapacagi tasi secsin (Ornek: A1): ");
                        setColor(0, 7);
                        scanf("%s", &oyuncu);

                        sutuntas = toupper(int(oyuncu[0])) - 64;
                        satirtas = oyuncu[1] - '0';
                        
                        if (matris[satirtas][sutuntas] == '2')
                            break;
                            
                        setColor(0, 12);
                        printf("Hatali giris! Lutfen tekrar deneyin.");
                        setColor(0, 7);
                    } while (matris[satirtas][sutuntas] != '2');
                    continue;
                }

                // Taþ yeme hamlesi kontrolü
                for (int j = 0; j < 4; j++)
                {
                    if (satirtas + yemey[j] == satirhamle && sutuntas + yemex[j] == sutunhamle && matris[satirhamle][sutunhamle] == '1')
                    {
                        matris[satirhamle][sutunhamle] = '2'; // Rakip taþýný ye
                        matris[satirtas][sutuntas] = ' ';     // Eski konumu boþalt
                        system("cls");
                        yazdirma();
                        setColor(0, 14);
                        printf("\n\n2. KULLANICI TAS YEDI !!!");
                        setColor(0, 7);
                        kullanici2 = 1;
                    }
                }
                
                // Normal hamle kontrolü
                for (int i = 0; i < 6; i++)
                {
                    if (satirtas + d2y[i] == satirhamle && sutuntas + d2x[i] == sutunhamle && matris[satirhamle][sutunhamle] == ' ')
                    {
                        matris[satirhamle][sutunhamle] = '2'; // Taþý yeni konuma taþý
                        matris[satirtas][sutuntas] = ' ';     // Eski konumu boþalt
                        system("cls");
                        yazdirma();
                        kullanici2 = 1;
                    }
                }
                break;
            } while (kullanici2 == 0);
        }
    }
}

// Ana fonksiyon - programýn baþlangýç noktasý
int main() {
    srand(time(NULL)); // Rastgele sayý üretecini baþlat
    baslangic();       // Oyun tahtasýný oluþtur ve taþlarý yerleþtir
    hamle();           // Oyunu baþlat
    return 0;
}
