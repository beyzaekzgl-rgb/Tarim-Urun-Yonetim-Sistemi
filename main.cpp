#include <stdio.h>
#include <vector>
using namespace std;
#include <string.h>
#include <fstream>

struct Urun{
    char isim[50];
    int miktar;
    char sehir[50];
};

void menugoster(){
    printf("\n----MENU----\n");
    printf("TARIM URUN SISTEMI\n");
    printf("1- URUN EKLE\n");
    printf("2- URUN LISTELE\n");
    printf("3- URUN SIL\n");
    printf("4- URUN ARA\n");
    printf("5- ISTATISTIK PANELI\n");
    printf("6- CIKIS\n");
}
void dosyayaKaydet(const vector<Urun> &liste){
    FILE *dosya=fopen("urunler.txt","w");

    if(dosya==NULL){
        printf("dosya calışma hatası");
        return;
    }
    for(int i=0;i<liste.size();i++){
        fprintf(dosya,"%s %d %s\n",liste[i].isim,liste[i].miktar,liste[i].sehir);

    }
    fclose(dosya);



}

void dosyadanYukle(vector<Urun> &liste){
    FILE *dosya=fopen("urunler.txt","r");
    if(dosya==NULL){
        return;
    }
    struct Urun gecici;

    while(fscanf(dosya, "%s %d %s",gecici.isim,&gecici.miktar,gecici.sehir)!=EOF){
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
    printf("Toplam Urun Miktari: %d kg/adet\n", toplam);
    printf("Stokta En Cok Bulunan Urun: %s (%d kg/adet)\n", liste[maxindeks].isim, maxmiktar);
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

    printf("urun basarıyla eklendi %s %d %s",yeniurun.isim,yeniurun.miktar,yeniurun.sehir);
    liste.push_back(yeniurun);

    dosyayaKaydet(liste);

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
void urunara(const vector<Urun> &liste){
    char aranacak[50];
    printf("aranacak urunun adını girin");
    scanf("%s",aranacak);

    int bulundu=0;

    for(int i=0;i<liste.size();i++){
        if(strcmp(aranacak,liste[i].isim)==0){
            printf("Urun adı: %s\n",liste[i].isim);
            printf("Urun miktarı: %d\n",liste[i].miktar);
            printf("Urunun uretildigi sehir: %s\n",liste[i].sehir);
            bulundu=1;

        }
    }

    if(bulundu==0){
        printf("urun bulunamadı.\n");
    }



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
            urunara(urunListesi);
            break;
            case 5:
            istatistikGoster(urunListesi);
            break;
            case 6:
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