#include <stdio.h>
#include <vector>
using namespace std;
#include <string.h>
#include <fstream>
#include <string>

struct Urun{
    char isim[50];
    int miktar;
    char sehir[50];
    char kategori[50];
    char ekimTarihi[12]; // GG.AA.YYYY
    char hasatTarihi[12]; // GG.AA.YYYY (Tahmini hasat)
    char stokDurumu[30];
};
string metniTemizle(const char* girdi) {
    string sonuc = "";
    int i = 0;
    while (girdi[i] != '\0') {
        unsigned char c1 = girdi[i];
        unsigned char c2 = girdi[i+1];

        if (c1 == 195) { 
            if (c2 == 188 || c2 == 156) { sonuc += 'u'; i += 2; continue; } 
            if (c2 == 182 || c2 == 150) { sonuc += 'o'; i += 2; continue; } 
            if (c2 == 167 || c2 == 135) { sonuc += 'c'; i += 2; continue; } 
        }
        else if (c1 == 196) { 
            if (c2 == 177 || c2 == 176) { sonuc += 'i'; i += 2; continue; } 
            if (c2 == 159 || c2 == 158) { sonuc += 'g'; i += 2; continue; } 
        }
        else if (c1 == 197) { 
            if (c2 == 159 || c2 == 158) { sonuc += 's'; i += 2; continue; } 
        }

        if (c1 >= 'A' && c1 <= 'Z') {
            sonuc += (c1 + 32);
        } else {
            sonuc += c1;
        }
        i++;
    }
    return sonuc;
}

// Yeni karşılaştırma fonksiyonumuz
bool kelimeKarsilastir(const char *str1, const char *str2) {
    return metniTemizle(str1) == metniTemizle(str2);
}

void menugoster(){
    printf("\n----MENU----\n");
    printf("TARIM URUN SISTEMI\n");
    printf("1- URUN EKLE\n");
    printf("2- URUN LISTELE\n");
    printf("3- URUN SIL\n");
    printf("4- AKILLI ARAMA/FİLTRELEME\n");
    printf("5- ISTATISTIK PANELI\n");
    printf("6- HASAT DURUMU SORGULA\n");
    printf("7- CIKIS\n");
}
void dosyayaKaydet(const vector<Urun> &liste){
    FILE *dosya=fopen("urunler.txt","w");

    if(dosya==NULL){
        printf("dosya calışma hatası");
        return;
    }
    for(int i=0;i<liste.size();i++){
        fprintf(dosya,"%s %d %s %s %s %s %s \n",liste[i].isim,liste[i].miktar,liste[i].sehir,liste[i].kategori,
        liste[i].ekimTarihi,liste[i].hasatTarihi,liste[i].stokDurumu);

    }
    fclose(dosya);



}

void dosyadanYukle(vector<Urun> &liste){
    FILE *dosya=fopen("urunler.txt","r");
    if(dosya==NULL){
        return;
    }
    struct Urun gecici;

    while(fscanf(dosya, "%s %d %s %s %s %s %s",gecici.isim,&gecici.miktar,gecici.sehir,gecici.kategori,
    gecici.ekimTarihi,gecici.hasatTarihi,gecici.stokDurumu)!=EOF){
        liste.push_back(gecici);

    }
    fclose(dosya);

}
void istatistikGoster(const vector<Urun> &liste){
    if(liste.size()==0){
        return;
    }

    int toplam=0;
    int maxmiktar=liste[0].miktar;
    int maxindeks=0;
    for(int i=0;i<liste.size();i++){
        toplam+=liste[i].miktar;

        if(liste[i].miktar>maxmiktar){
            maxmiktar=liste[i].miktar;
            maxindeks=i;
        }
    }
    printf("\n======= TARIM ISTATISTIK RAPORU =======\n");
    printf("Toplam Urun Cesidi : %lu\n", liste.size());
    printf("Toplam Urun Miktari: %d ton\n", toplam);
    printf("Stokta En Cok Bulunan Urun: %s (%d ton)\n", liste[maxindeks].isim, maxmiktar);
    printf("=======================================\n");



}
void urunekle(vector<Urun> &liste){
    printf("urun ekleme fonksıyonu\n");
    struct Urun yeniurun;

    printf("\nurun adını girin\n");
    scanf("%s",yeniurun.isim);

    printf("\nurun miktarını girin\n");
    scanf("%d",&yeniurun.miktar);

    printf("\nurun sehrini secin\n");
    scanf("%s",yeniurun.sehir);

    printf("\nurun kategorisini seçin\n");
    scanf("%s",yeniurun.kategori);

    printf("Ekim tarihini girin (GG.AA.YYYY): ");
    scanf("%s", yeniurun.ekimTarihi);

    printf("Tahmini hasat tarihini girin (GG.AA.YYYY): ");
    scanf("%s", yeniurun.hasatTarihi);

    int durumSecim;
    printf("Stok Durumu Secin:\n1- Depoda\n2- Satildi\n3- Hasat Bekleniyor\nSeciminiz: ");
    scanf("%d", &durumSecim);

    if(durumSecim == 1) strcpy(yeniurun.stokDurumu, "Depoda");
    else if(durumSecim == 2) strcpy(yeniurun.stokDurumu, "Satildi");
    else strcpy(yeniurun.stokDurumu, "Hasat Bekleniyor");



    liste.push_back(yeniurun);

    dosyayaKaydet(liste);

    printf("\nUrun basariyla eklendi!\n");

}
void urunlistele(const vector<Urun> &liste){
    printf("urun listleme fonksıyonu\n");
    for(int i=0;i<liste.size();i++){
        printf("\n Urun adı: %s",liste[i].isim);
        printf("\n Urun miktarı: %d",liste[i].miktar);
        printf("\n Urunun uretim sehri: %s",liste[i].sehir);
    }

}
void urunsil(vector<Urun> &liste){
    if(liste.size()==0){
        printf("\nsilinecek ürün yok\n");
        return;
    }

    printf("----Mevcut urunler----\n");
    for(int i=0;i<liste.size();i++){
        printf("%d- %s",i+1,liste[i].isim);

    }
    int silinecek;
    printf("silmek istediginiz numarayı secin");
    scanf("%d",&silinecek);

    liste.erase(liste.begin() + (silinecek - 1));
    dosyayaKaydet(liste);

}





bool giris(){
    char dogrukullanıcı[]="admin";
    char dogrusifre[]="123";

    char girilenkullanıcı[50];
    char girilensifre[50];

    int hak=3;

    while(hak>0){
        printf("kullanıcı adı girin\n");
        scanf("%s",girilenkullanıcı);
        printf("sifrenizi girin\n");
        scanf("%s",girilensifre);

        if(strcmp(girilenkullanıcı,dogrukullanıcı)==0 && strcmp(girilensifre,dogrusifre)==0){
            printf("giriş baarılı\n");
            return true;
        }else{
            
            hak--;
            printf("hatalı giriş kalan hakkınız: %d\n",hak);
        }



    }
    return false;




}
void akilliFiltrele(const vector<Urun> &liste){
    if(liste.size()==0){
        printf("\nlistelenecek urun yok\n");
        return;
    }
    char kelime[50];
    printf("\n aranacak urunu sehri ya da kategoriyi girin");
    scanf("%s",kelime);

    printf("\n----%s ICIN ARAMA SONUCLARI-----",kelime);
    int flag=0;

    for(int i=0;i<liste.size();i++){
        if(kelimeKarsilastir(liste[i].isim,kelime)||kelimeKarsilastir(liste[i].sehir,kelime) || kelimeKarsilastir(liste[i].kategori,kelime) ){
            printf("\nUrun adi: %s\n", liste[i].isim);
            printf("\nUrun miktari: %d ton\n", liste[i].miktar);
            printf("\nUretim sehri: %s\n", liste[i].sehir);
            printf("\nKategorisi: %s\n", liste[i].kategori);
           
            flag=1;

        }
            

    }

    if(flag==0){
        printf("\n aramanızla eslesen urun bulunamadı\n");

    }
}

long tarih(const char* tarihstr){
    int gun,ay,yıl;
    sscanf(tarihstr,"%d.%d.%d\n",&gun,&ay,&yıl);

    long toplamGun = yıl * 365 + gun;
    int aylarinGunleri[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    for (int i = 1; i < ay; i++) {
        toplamGun += aylarinGunleri[i];
    }
    return toplamGun;


}
void hasatDurumuSorgula(const vector<Urun> &liste) {
    if (liste.size() == 0) {
        printf("\nSistemde hic urun yok!\n");
        return;
    }

    char bugunStr[12];
    printf("\nBugunun tarihini girin (GG.AA.YYYY): ");
    scanf("%s", bugunStr);

    long bugunGun = tarih(bugunStr);

    printf("\n=====================================\n");
    printf("⚠️ HASADI 5 GUN ICINDE YAPILACAK URUNLER\n");
    printf("=====================================\n");
    int yaklasanBulundu = 0;
    for (int i = 0; i < liste.size(); i++) {
        // Sadece hasat bekleyen ürünlere bakıyoruz
        if (strcmp(liste[i].stokDurumu, "Hasat Bekleniyor") == 0) {
            long hasatGun = tarih(liste[i].hasatTarihi);
            long fark = hasatGun - bugunGun;

            // Hasat tarihine 0 ile 5 gün kalmışsa listele
            if (fark >= 0 && fark <= 5) {
                printf("- %s (%s tarihinde - %ld gun kaldi)\n", liste[i].isim, liste[i].hasatTarihi, fark);
                yaklasanBulundu = 1;
            }
        }
    }
    if (!yaklasanBulundu) printf("Yaklasan hasat bulunmamaktadir.\n");

    printf("\n=====================================\n");
    printf("⚠️ HASAT TARIHI GECMIS URUNLER\n");
    printf("=====================================\n");
    int gecenBulundu = 0;
    for (int i = 0; i < liste.size(); i++) {
        if (strcmp(liste[i].stokDurumu, "Hasat Bekleniyor") == 0) {
            long hasatGun = tarih(liste[i].hasatTarihi);
            long fark = hasatGun - bugunGun;

            // Hasat tarihi bugünden önceyse (fark negatifse) geçmiş demektir
            if (fark < 0) {
                printf("- %s (%s tarihinde - %ld gun gecmis!)\n", liste[i].isim, liste[i].hasatTarihi, -fark);
                gecenBulundu = 1;
            }
        }
    }
    if (!gecenBulundu) printf("Hasat tarihi gecmis urun bulunmamaktadir.\n");
    printf("=====================================\n");
}


int main(){
    int secim=0;
    int flag=1;
    vector<Urun> urunListesi;
    dosyadanYukle(urunListesi);

    if(giris()==false){
        return 0;
    }


   

    while(flag==1){
        menugoster();

        printf("seciminiz:");
        scanf("%d",&secim);

        switch(secim){
            case 1:
            
            urunekle(urunListesi);
            break;
            case 2:
            
            urunlistele(urunListesi);
            break;
            case 3:
            urunsil(urunListesi);
            break;
            case 4:
            akilliFiltrele(urunListesi);
            break;
            case 5:
            istatistikGoster(urunListesi);
            break;
            case 6:
            hasatDurumuSorgula(urunListesi);
            break;
            case 7:
            printf("cıkıs yapılıyor...");
            flag=0;
            break;
            default:
            printf("gecersiz islem yaptınız");
            break;

        }



    }
    return 0;

}