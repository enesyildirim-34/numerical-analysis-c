#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

double toplamacikarma(char *string, int *is);
double carpmabolme(char *string, int *is);
double kuvvet(char *string, int *is);
double trigolog(char *string, int *is);
double parantez(char *string, int *is);
double rakam(char *string, int *is);
char *xyerlestir(char *string, double *xdegeri);

double cozucu(const char *original_string, double x_val) {
    if (original_string == NULL) {
        fprintf(stderr, "Hata: cozucu'ye NULL ifade geldi.\n");
        return NAN;
    }
    char *input_str_copy = strdup(original_string);
    if (input_str_copy == NULL) {
        fprintf(stderr, "Hata: cozucu'de ifade kopyası için bellek ayrılamadı.\n");
        return NAN;
    }
    input_str_copy[strcspn(input_str_copy, "\n")] = '\0';

    char *degistirilmis = xyerlestir(input_str_copy, &x_val);
    free(input_str_copy);

    if (degistirilmis == NULL) {
        fprintf(stderr, "Hata: xyerlestir NULL döndürdü.\n");
        return NAN;
    }

    int i = 0;
    while (isspace((unsigned char)degistirilmis[i])) {
        i++;
    }

    if (degistirilmis[i] == '\0') {
        fprintf(stderr, "Hata: Boşlukları attıktan sonra ifade boş kaldı.\n");
        free(degistirilmis);
        return NAN;
    }

    double sonuc = toplamacikarma(degistirilmis, &i);

    int kontrol_idx = i;
    while (degistirilmis[kontrol_idx] != '\0' && isspace((unsigned char)degistirilmis[kontrol_idx])) {
        kontrol_idx++;
    }
    if (degistirilmis[kontrol_idx] != '\0') {
        fprintf(stderr, "Uyarı/Hata: İfade sonunda işlenmemiş karakterler: '%s'\n", degistirilmis + kontrol_idx);
    }

    free(degistirilmis);
    return sonuc;
}

char *xyerlestir(char *string_param, double *xdegeri) {
    char x_str_val[64];
    sprintf(x_str_val, "%.15g", *xdegeri);
    size_t x_str_len = strlen(x_str_val);
    size_t original_len = strlen(string_param);
    
    size_t max_new_len = original_len + (original_len * (x_str_len + 1)) + 1;
    char *gecicistring = (char*)malloc(max_new_len);
    if (gecicistring == NULL) {
        perror("xyerlestir: bellek ayrılamadı");
        return NULL;
    }

    int xi = 0;
    int xt = 0;

    while (string_param[xt] != '\0') {
        if (tolower(string_param[xt]) == 'x') {
            if (xt != 0 && isdigit((unsigned char)string_param[xt - 1])) {
                xi += sprintf(gecicistring + xi, "*%s", x_str_val);
            } else {
                xi += sprintf(gecicistring + xi, "%s", x_str_val);
            }
            xt++;
        } else {
            gecicistring[xi++] = string_param[xt++];
        }
        if (xi >= max_new_len - (x_str_len + 2) ) {
            fprintf(stderr, "xyerlestir: potansiyel tampon taşması, ifade çok uzun.\n");
            free(gecicistring);
            return NULL;
        }
    }
    gecicistring[xi] = '\0';
    return gecicistring;
}

double parantez(char *string, int *is){
    if (string[*is] == '(') {
        (*is)++;
    } else {
        fprintf(stderr, "Hata: Parantez bekleniyordu ama '%c' bulundu (konum %d)\n", string[*is], *is);
        return NAN;
    }
    double parantezicisonuc = toplamacikarma(string, is);
    if (string[*is] == ')') {
        (*is)++;
    } else {
        fprintf(stderr, "Hata: Kapanış parantezi bekleniyordu ama '%c' bulundu (konum %d)\n", string[*is], *is);
        return NAN;
    }
    return parantezicisonuc;
}

double rakam(char *string, int *is){
    char *basptr = string + *is;
    char *bitptr;
    double sonucrakam = strtod(basptr, &bitptr);

    if (basptr == bitptr) {
        fprintf(stderr, "Hata: Geçersiz sayı veya beklenmeyen karakter '%c' (konum %d)\n", string[*is], *is);
        return NAN;
    }
    *is = *is + (bitptr - basptr);
    return sonucrakam;
}

double trigolog(char *string, int *is){
    if (strncmp(string + *is, "pi", 2) == 0) {
        (*is) += 2;
        return 3.14159265358979323846;
    }
    if (string[*is] == 'e' && !isalpha(string[(*is)+1])) {
        (*is) += 1;
        return 2.71828182845904523536;
    }

    if (strncmp(string + *is, "cos", 3) == 0 && string[(*is) + 3] == '(') {
        (*is) += 3;
        return cos(parantez(string, is));
    }
    if (strncmp(string + *is, "sin", 3) == 0 && string[(*is) + 3] == '(') {
        (*is) += 3;
        return sin(parantez(string, is));
    }
    if (strncmp(string + *is, "tan", 3) == 0 && string[(*is) + 3] == '(') {
        (*is) += 3;
        return tan(parantez(string, is));
    }
    if (strncmp(string + *is, "cot", 3) == 0 && string[(*is) + 3] == '(') {
        (*is) += 3;
        double ic = parantez(string,is);
        if (tan(ic) == 0) {fprintf(stderr, "Hata: cot için tan(0)\n"); return NAN;}
        return 1.0/tan(ic);
    }
    if (strncmp(string + *is, "arccos", 6) == 0 && string[(*is) + 6] == '(') {
        (*is) += 6;
        return acos(parantez(string, is));
    }
    if (strncmp(string + *is, "arcsin", 6) == 0 && string[(*is) + 6] == '(') {
        (*is) += 6;
        return asin(parantez(string, is));
    }
    if (strncmp(string + *is, "arctan", 6) == 0 && string[(*is) + 6] == '(') {
        (*is) += 6;
        return atan(parantez(string, is));
    }
    if (strncmp(string + *is, "arccot", 6) == 0 && string[(*is) + 6] == '(') {
        (*is) += 6;
        double icdeger = parantez(string,is);
        if (icdeger == 0.0) return M_PI_2;
        if (icdeger > 0) return atan(1.0 / icdeger);
        return M_PI + atan(1.0 / icdeger);
    }
    if (strncmp(string + *is, "log", 3) == 0) {
        (*is) += 3;
        if (string[*is] == '_') {
             double usveyataban_veya_taban = parantez(string,is);
            if (string[*is] == '(') {
                double taban = usveyataban_veya_taban;
                double logus = parantez(string, is);
                if (taban <= 0 || taban == 1 || logus <= 0) {fprintf(stderr, "Hata: Geçersiz logaritma argümanları\n"); return NAN;}
                return log(logus) / log(taban);
            } else {
                double ortaklogus = usveyataban_veya_taban;
                if (ortaklogus <= 0) {fprintf(stderr, "Hata: Geçersiz log10 argümanı\n"); return NAN;}
                return log10(ortaklogus);
            }
        } else if (string[*is] == '(') {
            double ortaklogus = parantez(string, is);
            if (ortaklogus <= 0) {fprintf(stderr, "Hata: Geçersiz log10 argümanı\n"); return NAN;}
            return log10(ortaklogus);
        } else {
            fprintf(stderr, "Hata: log sonrası parantez veya alt çizgi bekleniyor.\n");
            return NAN;
        }
    }
    if (strncmp(string + *is, "ln", 2) == 0 && string[(*is) + 2] == '(') {
        (*is) += 2;
        double arg = parantez(string, is);
        if (arg <= 0) {fprintf(stderr, "Hata: Geçersiz ln argümanı\n"); return NAN;}
        return log(arg);
    }

    if (string[*is] == '(') {
        return parantez(string, is);
    } else if (isdigit((unsigned char)string[*is]) || string[*is] == '.' || (string[*is] == '-' && (isdigit((unsigned char)string[(*is)+1]) || string[(*is)+1] == '.' ) ) ) {
        return rakam(string, is);
    } else {
        fprintf(stderr, "Hata trigolog: Tanınmayan token '%c...' (konum %d)\n", string[*is], *is);
        return NAN;
    }
}

double kuvvet(char *string, int *is) {
    double sign = 1.0;
    if (string[*is] == '-') {
        sign = -1.0;
        (*is)++;
    } else if (string[*is] == '+') {
        (*is)++;
    }

    double sol_taraf = trigolog(string, is);
    sol_taraf *= sign;

    if (string[*is] == '^') {
        (*is)++;
        double sag_taraf = kuvvet(string, is);
        
        if (sol_taraf == 0.0 && sag_taraf == 0.0) {
            fprintf(stderr, "Hata: 0^0 tanımsızdır.\n");
            return NAN;
        }
        if (sol_taraf < 0 && fmod(sag_taraf, 1.0) != 0.0) {
             fprintf(stderr, "Hata: Negatif sayının rasyonel/gerçek üssü tanımsız (kompleks sonuç).\n");
             return NAN;
        }
        return pow(sol_taraf, sag_taraf);
    }
    return sol_taraf;
}

double carpmabolme(char *string, int *is) {
    double sonuc = kuvvet(string, is);
    while (string[*is] == '*' || string[*is] == '/') {
        char islem = string[*is];
        (*is)++;
        double ikincideger = kuvvet(string, is);
        if (islem == '*') {
            sonuc *= ikincideger;
        } else {
            if (ikincideger == 0.0) {
                fprintf(stderr, "Hata: Sıfıra bölme.\n");
                return NAN;
            }
            sonuc /= ikincideger;
        }
    }
    return sonuc;
}

double toplamacikarma(char *string, int *is) {
    double sonuc = carpmabolme(string, is);
    while (string[*is] == '+' || string[*is] == '-') {
        char islem = string[*is];
        (*is)++;
        double ikincideger = carpmabolme(string, is);
        if (islem == '+') {
            sonuc += ikincideger;
        } else {
            sonuc -= ikincideger;
        }
    }
    return sonuc;
}

typedef struct {
    double lowerlimit;
    double upperlimit;
    double mid;
    double lowersolution;
    double uppersolution;
    double midsolution;
    double epsilon;
} Data_KokBulma;

typedef struct {
    double lowerLimit;
    double xValue;
    double upperLimit;
    double lowerSolution;
    double upperSolution;
    double xSolution;
    double epsilon_h;
    double ileriFARK;
    double geriFARK;
    double merkeziFARK;
} Data_SayisalTurev;

typedef struct {
    double initialGuess;
    double previousGuess;
    double epsilon_kok;
    double fx;
    double dfx;
} Data_NewtonRaphson;

typedef struct {
    double lowerlimit_integral;
    double upperlimit_integral;
    double n_aralik;
} Data_Integral;

void Bisection_Yontemi();
void Regula_Falsi_Yontemi();
void Newton_Raphson_Yontemi();
void Matris_Tersi_Alma();
void Gauss_Eliminasyon_Yontemi();
void Gauss_Seidel_Yontemi();
void Sayisal_Turev_Hesapla();
void Simpson_Kurali();
void Trapez_Kurali();
void Gregory_Newton_Enterpolasyonu();

double turev_yaklasik(const char *str_ifade, double x_noktasi, double h_adimi) {
    double x_arti_h = x_noktasi + h_adimi;
    double x_eksi_h = x_noktasi - h_adimi;
    double fx_arti_h = cozucu(str_ifade, x_arti_h);
    double fx_eksi_h = cozucu(str_ifade, x_eksi_h);
    if (isnan(fx_arti_h) || isnan(fx_eksi_h)) return NAN;
    return (fx_arti_h - fx_eksi_h) / (2.0 * h_adimi);
}

double determinant(double **matrix, int n);
void inverse(double **matrix, double **inverse_mat, int n);

int main() {
    int option;
    printf("SAYISAL ANALIZ PROJESI\n");
    do {
        printf("\nBir yontem secin:\n");
        printf("1. Bisection Yontemi\n");
        printf("2. Regula-Falsi Yontemi\n");
        printf("3. Newton-Raphson Yontemi\n");
        printf("4. NxN Matrisin Tersi\n");
        printf("5. Gauss Eliminasyon Yontemi\n");
        printf("6. Gauss Seidel Yontemi\n");
        printf("7. Sayisal Turev (Merkezi, Ileri, Geri)\n");
        printf("8. Simpson Kurali (1/3 ve 3/8)\n");
        printf("9. Trapez Kurali\n");
        printf("10. Gregory Newton Enterpolasyonu\n");
        printf("0. Cikis\nSeciminiz: ");
        scanf("%d", &option);
        while(getchar() != '\n');

        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        switch (option) {
            case 1: Bisection_Yontemi(); break;
            case 2: Regula_Falsi_Yontemi(); break;
            case 3: Newton_Raphson_Yontemi(); break;
            case 4: Matris_Tersi_Alma(); break;
            case 5: Gauss_Eliminasyon_Yontemi(); break;
            case 6: Gauss_Seidel_Yontemi(); break;
            case 7: Sayisal_Turev_Hesapla(); break;
            case 8: Simpson_Kurali(); break;
            case 9: Trapez_Kurali(); break;
            case 10: Gregory_Newton_Enterpolasyonu(); break;
            case 0: printf("Programdan cikiliyor...\n"); break;
            default: printf("Gecersiz secim, tekrar deneyin.\n"); break;
        }
        if (option != 0) {
            printf("\nDevam etmek icin Enter'a basin...");
            getchar();
        }
    } while (option != 0);
    return 0;
}

void Bisection_Yontemi() {
    char ifade_str[256];
    Data_KokBulma veri;
    int iterasyon_sayaci = 0;
    const int MAX_ITERASYON = 1000;

    printf("--- Bisection Yontemi ---\n");
    printf("Fonksiyonu girin (degisken 'x'): ");
    fgets(ifade_str, sizeof(ifade_str), stdin);

    printf("Alt sinir (a) degerini girin: ");
    scanf("%lf", &veri.lowerlimit);
    printf("Ust sinir (b) degerini girin: ");
    scanf("%lf", &veri.upperlimit);
    printf("Epsilon (hata payi) degerini girin: ");
    scanf("%lf", &veri.epsilon);
    while(getchar() != '\n');

    veri.lowersolution = cozucu(ifade_str, veri.lowerlimit);
    veri.uppersolution = cozucu(ifade_str, veri.upperlimit);

    if (isnan(veri.lowersolution) || isnan(veri.uppersolution)) {
        printf("Fonksiyon sinir degerlerinde hesaplanamadi.\n");
        return;
    }

    if (veri.lowersolution * veri.uppersolution > 0) {
        printf("Verilen aralikta kok yoktur (f(a) * f(b) > 0).\n");
        return;
    }
    if (veri.lowersolution == 0) {printf("Kok bulundu: x = %lf\n", veri.lowerlimit); return;}
    if (veri.uppersolution == 0) {printf("Kok bulundu: x = %lf\n", veri.upperlimit); return;}


    printf("\nIterasyon   a         f(a)        b         f(b)        c         f(c)\n");
    printf("--------------------------------------------------------------------------------\n");

    do {
        veri.mid = (veri.lowerlimit + veri.upperlimit) / 2.0;
        veri.midsolution = cozucu(ifade_str, veri.mid);
        iterasyon_sayaci++;

        printf("%-10d %-10.6f %-10.6f %-10.6f %-10.6f %-10.6f %-10.6f\n",
               iterasyon_sayaci, veri.lowerlimit, veri.lowersolution,
               veri.upperlimit, veri.uppersolution, veri.mid, veri.midsolution);

        if (isnan(veri.midsolution) || iterasyon_sayaci > MAX_ITERASYON) {
            printf("Hata: f(c) hesaplanamadi veya maksimum iterasyona ulasildi.\n");
            return;
        }
        if (fabs(veri.midsolution) < veri.epsilon || (veri.upperlimit - veri.lowerlimit)/2.0 < veri.epsilon ) {
            printf("\nKok yaklasik olarak bulundu: x = %lf (f(x) = %lf)\n", veri.mid, veri.midsolution);
            return;
        }

        if (veri.lowersolution * veri.midsolution < 0) {
            veri.upperlimit = veri.mid;
            veri.uppersolution = veri.midsolution;
        } else {
            veri.lowerlimit = veri.mid;
            veri.lowersolution = veri.midsolution;
        }
    } while (1);
}

void Regula_Falsi_Yontemi() {
    char ifade_str[256];
    Data_KokBulma veri;
    int iterasyon_sayaci = 0;
    const int MAX_ITERASYON = 1000;

    printf("--- Regula-Falsi Yontemi ---\n");
    printf("Fonksiyonu girin (degisken 'x'): ");
    fgets(ifade_str, sizeof(ifade_str), stdin);

    printf("Alt sinir (a) degerini girin: ");
    scanf("%lf", &veri.lowerlimit);
    printf("Ust sinir (b) degerini girin: ");
    scanf("%lf", &veri.upperlimit);
    printf("Epsilon (hata payi) degerini girin: ");
    scanf("%lf", &veri.epsilon);
    while(getchar() != '\n');

    veri.lowersolution = cozucu(ifade_str, veri.lowerlimit);
    veri.uppersolution = cozucu(ifade_str, veri.upperlimit);

    if (isnan(veri.lowersolution) || isnan(veri.uppersolution)) {
        printf("Fonksiyon sinir degerlerinde hesaplanamadi.\n");
        return;
    }
    if (veri.lowersolution * veri.uppersolution > 0) {
        printf("Verilen aralikta kok yoktur (f(a) * f(b) > 0).\n");
        return;
    }
    if (veri.lowersolution == 0) {printf("Kok bulundu: x = %lf\n", veri.lowerlimit); return;}
    if (veri.uppersolution == 0) {printf("Kok bulundu: x = %lf\n", veri.upperlimit); return;}

    printf("\nIterasyon   a         f(a)        b         f(b)        c (yeni)  f(c)\n");
    printf("--------------------------------------------------------------------------------\n");
    double c_onceki = veri.upperlimit;

    do {
        if (fabs(veri.uppersolution - veri.lowersolution) < 1e-9) {
            printf("Hata: f(b) - f(a) çok küçük, Regula-Falsi uygulanamıyor.\n");
            return;
        }
        veri.mid = (veri.lowerlimit * veri.uppersolution - veri.upperlimit * veri.lowersolution) / (veri.uppersolution - veri.lowersolution);
        veri.midsolution = cozucu(ifade_str, veri.mid);
        iterasyon_sayaci++;

        printf("%-10d %-10.6f %-10.6f %-10.6f %-10.6f %-10.6f %-10.6f\n",
               iterasyon_sayaci, veri.lowerlimit, veri.lowersolution,
               veri.upperlimit, veri.uppersolution, veri.mid, veri.midsolution);

        if (isnan(veri.midsolution) || iterasyon_sayaci > MAX_ITERASYON) {
            printf("Hata: f(c) hesaplanamadi veya maksimum iterasyona ulasildi.\n");
            return;
        }

        if (fabs(veri.midsolution) < veri.epsilon || fabs(veri.mid - c_onceki) < veri.epsilon) {
            printf("\nKok yaklasik olarak bulundu: x = %lf (f(x) = %lf)\n", veri.mid, veri.midsolution);
            return;
        }
        c_onceki = veri.mid;

        if (veri.lowersolution * veri.midsolution < 0) {
            veri.upperlimit = veri.mid;
            veri.uppersolution = veri.midsolution;
        } else {
            veri.lowerlimit = veri.mid;
            veri.lowersolution = veri.midsolution;
        }
    } while (1);
}

void Newton_Raphson_Yontemi() {
    char ifade_str[256];
    Data_NewtonRaphson veri;
    int iterasyon_sayaci = 0;
    const int MAX_ITERASYON = 100;
    double h_turev_icin = 1e-6;

    printf("--- Newton-Raphson Yontemi ---\n");
    printf("Fonksiyonu girin (degisken 'x'): ");
    fgets(ifade_str, sizeof(ifade_str), stdin);

    printf("Baslangic tahmini (x0) degerini girin: ");
    scanf("%lf", &veri.initialGuess);
    printf("Epsilon (hata payi) degerini girin: ");
    scanf("%lf", &veri.epsilon_kok);
    while(getchar() != '\n');

    printf("\nIterasyon   x_k       f(x_k)      f'(x_k)     x_{k+1}\n");
    printf("--------------------------------------------------------------\n");

    do {
        veri.fx = cozucu(ifade_str, veri.initialGuess);
        veri.dfx = turev_yaklasik(ifade_str, veri.initialGuess, h_turev_icin);
        iterasyon_sayaci++;

        if (isnan(veri.fx) || isnan(veri.dfx)) {
            printf("Hata: f(x) veya f'(x) hesaplanamadi.\n");
            return;
        }

        printf("%-10d %-10.6f %-10.6f %-10.6f",
               iterasyon_sayaci, veri.initialGuess, veri.fx, veri.dfx);

        if (fabs(veri.dfx) < 1e-9) {
            printf(" Hata: Turev sifira yakin, yontem durdu.\n");
            return;
        }

        veri.previousGuess = veri.initialGuess;
        veri.initialGuess = veri.previousGuess - (veri.fx / veri.dfx);
        printf(" %-10.6f\n", veri.initialGuess);

        if (fabs(veri.initialGuess - veri.previousGuess) < veri.epsilon_kok || fabs(veri.fx) < veri.epsilon_kok) {
            printf("\nKok yaklasik olarak bulundu: x = %lf (f(x) = %lf)\n", veri.initialGuess, cozucu(ifade_str, veri.initialGuess));
            return;
        }
        if (iterasyon_sayaci > MAX_ITERASYON) {
            printf("Maksimum iterasyona ulasildi, kok bulunamadi.\n");
            return;
        }
    } while (1);
}

void Sayisal_Turev_Hesapla() {
    char ifade_str[256];
    Data_SayisalTurev veri;

    printf("--- Sayisal Turev Hesaplama ---\n");
    printf("Fonksiyonu girin (degisken 'x'): ");
    fgets(ifade_str, sizeof(ifade_str), stdin);

    printf("Turevin hesaplanacagi x noktasini girin: ");
    scanf("%lf", &veri.xValue);
    printf("h (epsilon) adim degerini girin (orn: 0.001): ");
    scanf("%lf", &veri.epsilon_h);
    while(getchar() != '\n');

    double x_plus_h = veri.xValue + veri.epsilon_h;
    double x_minus_h = veri.xValue - veri.epsilon_h;

    veri.xSolution = cozucu(ifade_str, veri.xValue);
    veri.upperSolution = cozucu(ifade_str, x_plus_h);
    veri.lowerSolution = cozucu(ifade_str, x_minus_h);

    if (isnan(veri.xSolution) || isnan(veri.upperSolution) || isnan(veri.lowerSolution)) {
        printf("Hata: Fonksiyon degerleri hesaplanamadi.\n");
        return;
    }

    veri.ileriFARK = (veri.upperSolution - veri.xSolution) / veri.epsilon_h;
    veri.geriFARK = (veri.xSolution - veri.lowerSolution) / veri.epsilon_h;
    veri.merkeziFARK = (veri.upperSolution - veri.lowerSolution) / (2.0 * veri.epsilon_h);

    printf("\nx = %lf, h = %lf icin:\n", veri.xValue, veri.epsilon_h);
    printf("f(x-h) = f(%.4f) = %.6f\n", x_minus_h, veri.lowerSolution);
    printf("f(x)   = f(%.4f) = %.6f\n", veri.xValue, veri.xSolution);
    printf("f(x+h) = f(%.4f) = %.6f\n", x_plus_h, veri.upperSolution);
    printf("\nIleri Farklar Yontemi ile Turev: %lf\n", veri.ileriFARK);
    printf("Geri Farklar Yontemi ile Turev:  %lf\n", veri.geriFARK);
    printf("Merkezi Farklar Yontemi ile Turev: %lf\n", veri.merkeziFARK);
}

void Trapez_Kurali() {
    char ifade_str[256];
    Data_Integral veri;
    double toplam_ara_degerler = 0;
    double h_adim;
    int n_int;

    printf("--- Trapez Kurali ile Integral Hesabi ---\n");
    printf("Fonksiyonu girin (degisken 'x'): ");
    fgets(ifade_str, sizeof(ifade_str), stdin);

    printf("Integral alt sinir (a) degerini girin: ");
    scanf("%lf", &veri.lowerlimit_integral);
    printf("Integral ust sinir (b) degerini girin: ");
    scanf("%lf", &veri.upperlimit_integral);
    printf("Aralik sayisini (n) girin (pozitif tam sayi): ");
    scanf("%lf", &veri.n_aralik);
    while(getchar() != '\n');
    n_int = (int)veri.n_aralik;

    if (n_int <= 0) {
        printf("Hata: n degeri pozitif bir tam sayi olmalidir.\n");
        return;
    }
    if (veri.upperlimit_integral < veri.lowerlimit_integral) {
        printf("Uyari: Ust sinir alt sinirdan kucuk, sinirlar yer degistiriliyor ve sonuc negatif olacak.\n");
        double temp = veri.upperlimit_integral;
        veri.upperlimit_integral = veri.lowerlimit_integral;
        veri.lowerlimit_integral = temp;
    }

    h_adim = (veri.upperlimit_integral - veri.lowerlimit_integral) / n_int;
    double fa = cozucu(ifade_str, veri.lowerlimit_integral);
    double fb = cozucu(ifade_str, veri.upperlimit_integral);

    if (isnan(fa) || isnan(fb)) {
        printf("Hata: Fonksiyon sinir degerlerinde hesaplanamadi.\n");
        return;
    }

    for (int i = 1; i < n_int; ++i) {
        double x_i = veri.lowerlimit_integral + i * h_adim;
        double fx_i = cozucu(ifade_str, x_i);
        if (isnan(fx_i)) {
            printf("Hata: f(x_%d) = f(%lf) hesaplanamadi.\n", i, x_i);
            return;
        }
        toplam_ara_degerler += fx_i;
    }

    double integral_sonucu = (h_adim / 2.0) * (fa + fb + 2.0 * toplam_ara_degerler);
    printf("\nTrapez kurali ile yaklasik integral degeri: %lf\n", integral_sonucu);
}

void Simpson_Kurali() {
    char ifade_str[256];
    Data_Integral veri;
    double h_adim;
    int n_int;

    printf("--- Simpson Kurali ile Integral Hesabi ---\n");
    printf("Fonksiyonu girin (degisken 'x'): ");
    fgets(ifade_str, sizeof(ifade_str), stdin);

    printf("Integral alt sinir (a) degerini girin: ");
    scanf("%lf", &veri.lowerlimit_integral);
    printf("Integral ust sinir (b) degerini girin: ");
    scanf("%lf", &veri.upperlimit_integral);
    printf("Aralik sayisini (n) girin: ");
    scanf("%lf", &veri.n_aralik);
    while(getchar() != '\n');
    n_int = (int)veri.n_aralik;

    if (veri.upperlimit_integral < veri.lowerlimit_integral) {
        printf("Uyari: Ust sinir alt sinirdan kucuk, sonucun isareti tersine donecek.\n");
    }

    if (n_int % 2 != 0 && n_int > 0) {
        printf("Simpson 1/3 icin n cift olmalidir. n=%d girildi.\n", n_int);
        printf("Simpson 3/8 icin n, 3'un kati olmalidir.\n");
        printf("Lutfen n degerini kontrol edin.\n");
        if (n_int <= 0) { printf("Hata: n pozitif olmalidir.\n"); return; }
    } else if (n_int <= 0) {
        printf("Hata: n pozitif olmalidir.\n"); return;
    }

    h_adim = (veri.upperlimit_integral - veri.lowerlimit_integral) / n_int;
    double fa = cozucu(ifade_str, veri.lowerlimit_integral);
    double fb = cozucu(ifade_str, veri.upperlimit_integral);

    if (isnan(fa) || isnan(fb)) {
        printf("Hata: Fonksiyon sinir degerlerinde hesaplanamadi.\n");
        return;
    }

    double toplam_tek_indeksler = 0;
    double toplam_cift_indeksler = 0;

    if (n_int % 2 == 0) {
        printf("Simpson 1/3 Kurali kullaniliyor (n=%d cift).\n", n_int);
        for (int i = 1; i < n_int; ++i) {
            double x_i = veri.lowerlimit_integral + i * h_adim;
            double fx_i = cozucu(ifade_str, x_i);
            if (isnan(fx_i)) {
                printf("Hata: f(x_%d) = f(%lf) hesaplanamadi.\n", i, x_i);
                return;
            }
            if (i % 2 != 0) {
                toplam_tek_indeksler += fx_i;
            } else {
                toplam_cift_indeksler += fx_i;
            }
        }
        double integral_sonucu_1_3 = (h_adim / 3.0) * (fa + fb + 4.0 * toplam_tek_indeksler + 2.0 * toplam_cift_indeksler);
        printf("Simpson 1/3 ile yaklasik integral degeri: %lf\n", integral_sonucu_1_3);
    }

    if (n_int % 3 == 0 && n_int >=3) {
        printf("Simpson 3/8 Kurali da uygulanabilir (n=%d, 3'un kati).\n", n_int);
        double sum_3_8 = fa + fb;
        for (int i = 1; i < n_int; i++) {
            double x_i = veri.lowerlimit_integral + i * h_adim;
            double fx_i = cozucu(ifade_str, x_i);
            if (isnan(fx_i)) {
                printf("Hata: f(x_%d) = f(%lf) hesaplanamadi (3/8 için).\n", i, x_i);
                sum_3_8 = NAN;
                break;
            }
            if (i % 3 == 0) {
                sum_3_8 += 2 * fx_i;
            } else {
                sum_3_8 += 3 * fx_i;
            }
        }
        if (!isnan(sum_3_8)) {
            double integral_sonucu_3_8 = (3.0 * h_adim / 8.0) * sum_3_8;
            printf("Simpson 3/8 ile yaklasik integral degeri: %lf\n", integral_sonucu_3_8);
        }
    }
    if (n_int % 2 != 0 && (n_int % 3 != 0 || n_int < 3)) {
         printf("Girilen n=%d degeri Simpson kurallari icin uygun degil.\n", n_int);
    }
}

void Matris_Tersi_Alma() {
    int n, i, j;
    double **matrix, **invMatrix, det_val;
    printf("--- NxN Matrisin Tersi ---\n");
    printf("Matrisin boyutunu girin (N): ");
    scanf("%d", &n);
    if (n <= 0) { printf("Gecersiz matris boyutu.\n"); getchar(); return; }

    matrix = (double**)malloc(n * sizeof(double*));
    invMatrix = (double**)malloc(n * sizeof(double*));
    if(matrix == NULL || invMatrix == NULL) {
        printf("Matrisler icin bellek ayrılamadı.\n");
        if(matrix) free(matrix); if(invMatrix) free(invMatrix);
        getchar(); return;
    }

    for (i = 0; i < n; i++) {
        matrix[i] = (double*)malloc(n * sizeof(double));
        invMatrix[i] = (double*)malloc(n * sizeof(double));
        if(matrix[i] == NULL || invMatrix[i] == NULL) {
            printf("Matris satirlari icin bellek ayrılamadı.\n");
            for(j=0; j<=i; ++j) { if(matrix[j]) free(matrix[j]); if(invMatrix[j]) free(invMatrix[j]);}
            free(matrix); free(invMatrix);
            getchar(); return;
        }
    }

    printf("Matris elemanlarini girin:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("Matris[%d][%d]: ", i + 1, j + 1);
            scanf("%lf", &matrix[i][j]);
        }
    }
    while(getchar() != '\n');

    printf("\nGirilen Matris:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) printf("%10.4f ", matrix[i][j]);
        printf("\n");
    }

    det_val = determinant(matrix, n);
    printf("\nDeterminant: %lf\n", det_val);

    if (fabs(det_val) < 1e-9) {
        printf("Determinant sifir, matrisin tersi yoktur.\n");
    } else {
        inverse(matrix, invMatrix, n);
        printf("\nMatrisin Tersi:\n");
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) printf("%10.4f ", invMatrix[i][j]);
            printf("\n");
        }
    }

    for (i = 0; i < n; i++) {
        free(matrix[i]);
        free(invMatrix[i]);
    }
    free(matrix);
    free(invMatrix);
}

double determinant(double **matrix, int n) {
    double det = 0;
    if (n < 1) return NAN;
    if (n == 1) {
        return matrix[0][0];
    }
    if (n == 2) {
        return (matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0]);
    }
    double **submatrix = (double **)malloc((n - 1) * sizeof(double *));
    if(submatrix == NULL) {fprintf(stderr, "Submatrix icin bellek hatasi\n"); return NAN;}
    for (int i = 0; i < n - 1; i++) {
        submatrix[i] = (double *)malloc((n - 1) * sizeof(double));
        if(submatrix[i] == NULL) {
            fprintf(stderr, "Submatrix satiri icin bellek hatasi\n");
            for(int k=0; k<i; ++k) free(submatrix[k]);
            free(submatrix); return NAN;
        }
    }

    for (int x = 0; x < n; x++) {
        int subi = 0;
        for (int i = 1; i < n; i++) {
            int subj = 0;
            for (int j = 0; j < n; j++) {
                if (j == x) continue;
                submatrix[subi][subj] = matrix[i][j];
                subj++;
            }
            subi++;
        }
        det += (pow(-1, x) * matrix[0][x] * determinant(submatrix, n - 1));
    }
    for (int i = 0; i < n - 1; i++) {
        free(submatrix[i]);
    }
    free(submatrix);
    return det;
}

void inverse(double **matrix, double **inverse_mat, int n) {
    double det_val = determinant(matrix, n);
    if (fabs(det_val) < 1e-9 || n < 1) {
        return;
    }
    if (n == 1) {
        inverse_mat[0][0] = 1.0 / matrix[0][0];
        return;
    }

    double **cofactor_matrix = (double **)malloc(n * sizeof(double *));
    if(cofactor_matrix == NULL) {fprintf(stderr, "Kofaktor matrisi icin bellek hatasi\n"); return;}

    for (int i = 0; i < n; i++) {
        cofactor_matrix[i] = (double *)malloc(n * sizeof(double));
         if(cofactor_matrix[i] == NULL) {
            fprintf(stderr, "Kofaktor matris satiri icin bellek hatasi\n");
            for(int k=0; k<i; ++k) free(cofactor_matrix[k]);
            free(cofactor_matrix); return;
        }
    }
    double **submatrix = (double **)malloc((n - 1) * sizeof(double *));
     if(submatrix == NULL) {
        fprintf(stderr, "Inverse icinde submatrix icin bellek hatasi\n");
        for(int i=0; i<n; ++i) free(cofactor_matrix[i]); free(cofactor_matrix); return;
    }
    for (int i = 0; i < n - 1; i++) {
        submatrix[i] = (double *)malloc((n - 1) * sizeof(double));
        if(submatrix[i] == NULL) {
            fprintf(stderr, "Inverse icinde submatrix satiri icin bellek hatasi\n");
            for(int k=0; k<i; ++k) free(submatrix[k]); free(submatrix);
            for(int k=0; k<n; ++k) free(cofactor_matrix[k]); free(cofactor_matrix); return;
        }
    }

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int subi = 0;
            for (int i = 0; i < n; i++) {
                if (i == r) continue;
                int subj = 0;
                for (int j = 0; j < n; j++) {
                    if (j == c) continue;
                    submatrix[subi][subj] = matrix[i][j];
                    subj++;
                }
                subi++;
            }
            cofactor_matrix[r][c] = pow(-1, r + c) * determinant(submatrix, n - 1);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inverse_mat[j][i] = cofactor_matrix[i][j] / det_val;
        }
    }

    for (int i = 0; i < n - 1; i++) free(submatrix[i]);
    free(submatrix);
    for (int i = 0; i < n; i++) free(cofactor_matrix[i]);
    free(cofactor_matrix);
}

void Gauss_Eliminasyon_Yontemi() {
    int n, i, j, k;
    double **aug_matrix;
    double *x_solution;

    printf("--- Gauss Eliminasyon Yontemi ---\n");
    printf("Denklem sayisini (N) girin: ");
    scanf("%d", &n);
    if (n <= 0) { printf("Gecersiz denklem sayisi.\n"); getchar(); return; }

    aug_matrix = (double**)malloc(n * sizeof(double*));
    x_solution = (double*)malloc(n * sizeof(double));
    if(aug_matrix == NULL || x_solution == NULL) {
        printf("Gauss icin ana bellek ayrılamadı.\n");
        if(aug_matrix) free(aug_matrix); if(x_solution) free(x_solution);
        getchar(); return;
    }
    for(i=0; i<n; ++i) {
        aug_matrix[i] = (double*)malloc((n+1) * sizeof(double));
        if(aug_matrix[i] == NULL) {
            printf("Gauss matris satiri icin bellek ayrılamadı.\n");
            for(j=0; j<i; ++j) free(aug_matrix[j]);
            free(aug_matrix); free(x_solution);
            getchar(); return;
        }
    }

    printf("Katsayilar matrisini (A) ve sonuc vektorunu (B) girin:\n");
    for(i=0; i<n; ++i) {
        printf("Denklem %d:\n", i+1);
        for(j=0; j<n; ++j) {
            printf("  A[%d][%d] (x%d katsayisi): ", i+1, j+1, j+1);
            scanf("%lf", &aug_matrix[i][j]);
        }
        printf("  B[%d] (denklemin sonucu): ", i+1);
        scanf("%lf", &aug_matrix[i][n]);
    }
    while(getchar() != '\n');

    for(i=0; i<n; ++i) {
        int max_row = i;
        for(k=i+1; k<n; ++k) {
            if(fabs(aug_matrix[k][i]) > fabs(aug_matrix[max_row][i])) {
                max_row = k;
            }
        }
        if (max_row != i) {
            double *temp_row = aug_matrix[i];
            aug_matrix[i] = aug_matrix[max_row];
            aug_matrix[max_row] = temp_row;
        }

        if(fabs(aug_matrix[i][i]) < 1e-9) {
            printf("Hata: Pivot elemani sifir, sistem tekil olabilir veya sonsuz cozumu olabilir.\n");
            for(k=0; k<n; ++k) free(aug_matrix[k]);
            free(aug_matrix); free(x_solution);
            return;
        }

        for(k=i+1; k<n; ++k) {
            double factor = aug_matrix[k][i] / aug_matrix[i][i];
            for(j=i; j<=n; ++j) {
                aug_matrix[k][j] -= factor * aug_matrix[i][j];
            }
        }
    }

    for(i=n-1; i>=0; --i) {
        x_solution[i] = aug_matrix[i][n];
        for(j=i+1; j<n; ++j) {
            x_solution[i] -= aug_matrix[i][j] * x_solution[j];
        }
        x_solution[i] /= aug_matrix[i][i];
    }

    printf("\nDenklem sisteminin cozumu:\n");
    for(i=0; i<n; ++i) {
        printf("x%d = %lf\n", i+1, x_solution[i]);
    }

    for(i=0; i<n; ++i) free(aug_matrix[i]);
    free(aug_matrix);
    free(x_solution);
}

void Gauss_Seidel_Yontemi() {
    int n, i, j, iterasyon_sayaci = 0;
    const int MAX_ITERASYON_GS = 500;
    double **A_matrisi;
    double *B_vektoru;
    double *x_guncel, *x_onceki;
    double epsilon_gs, hata_payi;

    printf("--- Gauss-Seidel Yontemi ---\n");
    printf("Denklem sayisini (N) girin: ");
    scanf("%d", &n);
    if (n <= 0) { printf("Gecersiz denklem sayisi.\n"); getchar(); return; }

    A_matrisi = (double**)malloc(n * sizeof(double*));
    B_vektoru = (double*)malloc(n * sizeof(double));
    x_guncel = (double*)malloc(n * sizeof(double));
    x_onceki = (double*)malloc(n * sizeof(double));

    if(!A_matrisi || !B_vektoru || !x_guncel || !x_onceki) {
        printf("Gauss-Seidel icin bellek ayrılamadı.\n");
        if(A_matrisi) { for(i=0;i<n;i++) if(A_matrisi[i]) free(A_matrisi[i]); free(A_matrisi); }
        if(B_vektoru) free(B_vektoru); if(x_guncel) free(x_guncel); if(x_onceki) free(x_onceki);
        getchar(); return;
    }
    for(i=0; i<n; ++i) {
        A_matrisi[i] = (double*)malloc(n * sizeof(double));
        if(!A_matrisi[i]) {
            printf("Gauss-Seidel matris satiri icin bellek ayrılamadı.\n");
            exit(EXIT_FAILURE);
        }
    }

    printf("Katsayilar matrisini (A) girin:\n");
    for(i=0; i<n; ++i) {
        for(j=0; j<n; ++j) {
            printf("  A[%d][%d]: ", i+1, j+1);
            scanf("%lf", &A_matrisi[i][j]);
        }
    }
    printf("Sonuc vektorunu (B) girin:\n");
    for(i=0; i<n; ++i) {
        printf("  B[%d]: ", i+1);
        scanf("%lf", &B_vektoru[i]);
    }
    printf("Baslangic x tahminlerini girin (genellikle 0 alinir):\n");
    for(i=0; i<n; ++i) {
        printf("  x%d_baslangic: ", i+1);
        scanf("%lf", &x_guncel[i]);
    }
    printf("Epsilon (hata toleransi) degerini girin: ");
    scanf("%lf", &epsilon_gs);
    while(getchar() != '\n');

    printf("\nIterasyon   ");
    for(i=0; i<n; ++i) printf("x%d        ", i+1);
    printf("Hata\n");
    printf("-----------------------------------------------------------------\n");

    do {
        iterasyon_sayaci++;
        hata_payi = 0.0;

        for(i=0; i<n; ++i) x_onceki[i] = x_guncel[i];

        for(i=0; i<n; ++i) {
            double toplam = B_vektoru[i];
            for(j=0; j<n; ++j) {
                if (i != j) {
                    toplam -= A_matrisi[i][j] * x_guncel[j];
                }
            }
            if (fabs(A_matrisi[i][i]) < 1e-9) {
                printf("\nHata: Diyagonal eleman A[%d][%d] sifir, bolme hatasi.\n", i+1, i+1);
                for(j=0; j<n; ++j) free(A_matrisi[j]); free(A_matrisi);
                free(B_vektoru); free(x_guncel); free(x_onceki);
                return;
            }
            x_guncel[i] = toplam / A_matrisi[i][i];
        }

        for(i=0; i<n; ++i) {
            double fark = fabs(x_guncel[i] - x_onceki[i]);
            if (fark > hata_payi) {
                hata_payi = fark;
            }
        }
        printf("%-10d ", iterasyon_sayaci);
        for(i=0; i<n; ++i) printf("%-10.6f ", x_guncel[i]);
        printf("%-10.6e\n", hata_payi);


        if (hata_payi < epsilon_gs) {
            printf("\nSonuc %d iterasyonda bulundu.\n", iterasyon_sayaci);
            break;
        }
        if (iterasyon_sayaci >= MAX_ITERASYON_GS) {
            printf("\nMaksimum iterasyona ulasildi, yakinSama olmadi veya yavas.\n");
            break;
        }

    } while (1);

    printf("\nDenklem sisteminin cozumu:\n");
    for(i=0; i<n; ++i) {
        printf("x%d = %lf\n", i+1, x_guncel[i]);
    }

    for(i=0; i<n; ++i) free(A_matrisi[i]);
    free(A_matrisi);
    free(B_vektoru);
    free(x_guncel);
    free(x_onceki);
}

void Gregory_Newton_Enterpolasyonu() {
    int n, i, j;
    double *X_noktalari, *Y_noktalari;
    double **Fark_Tablosu;
    double interpolasyon_x_degeri, sonuc_y, h_aralik, s_degeri, carpim_terimi;

    printf("--- Gregory-Newton Ileri Fark Enterpolasyonu ---\n");
    printf("Kac adet (x, y) veri noktasi gireceksiniz? (N): ");
    scanf("%d", &n);
    if (n <= 1) { printf("Enterpolasyon icin en az 2 nokta gereklidir.\n"); getchar(); return; }

    X_noktalari = (double*)malloc(n * sizeof(double));
    Y_noktalari = (double*)malloc(n * sizeof(double));
    Fark_Tablosu = (double**)malloc(n * sizeof(double*));
    if(!X_noktalari || !Y_noktalari || !Fark_Tablosu) { exit(EXIT_FAILURE); }

    for(i=0; i<n; ++i) {
        Fark_Tablosu[i] = (double*)malloc(n * sizeof(double));
        if(!Fark_Tablosu[i]) { exit(EXIT_FAILURE); }
    }

    printf("Veri noktalarini (x y) seklinde girin (x degerleri esit aralikli olmali ve sirali olmali):\n");
    for(i=0; i<n; ++i) {
        printf("Nokta %d (x y): ", i+1);
        scanf("%lf %lf", &X_noktalari[i], &Y_noktalari[i]);
        Fark_Tablosu[i][0] = Y_noktalari[i];
    }
    printf("Enterpolasyon yapilacak x degerini girin: ");
    scanf("%lf", &interpolasyon_x_degeri);
    while(getchar() != '\n');

    if (n > 1) {
        h_aralik = X_noktalari[1] - X_noktalari[0];
        for(i=1; i<n-1; ++i) {
            if (fabs((X_noktalari[i+1] - X_noktalari[i]) - h_aralik) > 1e-6 * fabs(h_aralik) ) {
                printf("Hata: x degerleri esit aralikli degil!\n");
                for(j=0; j<n; ++j) free(Fark_Tablosu[j]); free(Fark_Tablosu);
                free(X_noktalari); free(Y_noktalari);
                return;
            }
        }
         if (h_aralik == 0 && n > 1) {
            printf("Hata: h aralığı sıfır (x değerleri aynı).\n");
            for(j=0; j<n; ++j) free(Fark_Tablosu[j]); free(Fark_Tablosu);
            free(X_noktalari); free(Y_noktalari);
            return;
        }
    } else {
        h_aralik = 1.0;
    }

    for(j=1; j<n; ++j) {
        for(i=0; i<n-j; ++i) {
            Fark_Tablosu[i][j] = Fark_Tablosu[i+1][j-1] - Fark_Tablosu[i][j-1];
        }
    }

    printf("\nIleri Farklar Tablosu:\n   x      y");
    for(j=1; j<n; ++j) printf("     delta^%d y", j);
    printf("\n----------------------------------------------------------\n");
    for(i=0; i<n; ++i) {
        printf("%7.2f %7.2f", X_noktalari[i], Y_noktalari[i]);
        for(j=1; j<n-i; ++j) {
            printf(" %11.4f", Fark_Tablosu[i][j]);
        }
        printf("\n");
    }

    s_degeri = (interpolasyon_x_degeri - X_noktalari[0]) / h_aralik;
    sonuc_y = Fark_Tablosu[0][0];
    carpim_terimi = 1.0;

    for(j=1; j<n; ++j) {
        carpim_terimi = carpim_terimi * (s_degeri - (j - 1)) / j;
        sonuc_y += carpim_terimi * Fark_Tablosu[0][j];
    }

    printf("\nx = %lf icin enterpole edilmis y degeri: %lf\n", interpolasyon_x_degeri, sonuc_y);

    for(i=0; i<n; ++i) free(Fark_Tablosu[i]);
    free(Fark_Tablosu);
    free(X_noktalari);
    free(Y_noktalari);
}
