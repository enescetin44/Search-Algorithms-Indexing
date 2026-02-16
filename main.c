#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*Ýlk baþta açýlan dosyadaki verinin ilk satýrýndan þirketin eleman sayisi bilgisi(N) okunmuþtur. 
Ardýndan N deðerine kadar olan bir döngü ile bütün elemanlar girilmeye baþlanmýþtýr. 
Ýlk eleman oluþturulurken direkt oluþturulmuþ diðer elemanlar personelekle fonksiyonuna o elemanýn ismi,
yaþý,maaþý ve onun baðlanacaðý elemanýn adresi gönderilerek oluþturulmuþtur.
Elemanlar eklenirken bir elemana baðlý ilk eleman altýna eklenmiþ ancak bir elemana baðlý birinci eleman dýþýndaki elemanlar 
kendinden bir önceki çalýþan elemana baðlanmýþtýr. Yani alt elemanlarýn ilki o elemana kalanlar birbirine saða gidecek þekilde baðlanmýþtýr. 
Eleman ekleme iþlemleri bittikten sonra her seviyedeki eleman sayýsý seviye_eleman_sayisi fonkisyonu aracýlýðýyla bulunup ekrana yazdýrýlmýþtýr.
Bu fonksiyon recursive bir þekilde kendini çaðýrarak alta ve saða giderek eleman_sayisi dizisinin eleman_sayisi[seviye] elemanýný artýrarak hesaplar.
Ardýndan kaçýncý seviyedeki en yüksek alt elemana sahip olan elemanýn arandýðý kullanýcýdan istenmiþtir ve o satýrdaki bütün elemanlar 
en_cok_calisan_olan fonksiyonu yardýmý ile her elemanýn alt eleman sayisini hesaplayan kisielemansayisi fonksiyonuna gönderilmiþtir. Bu iþlem için recursive fonksiyon kullanýlmýþtýr. 
Herhangi bir eleman o ana kadar en yüksek olarak hesaplanan elemandan daha  fazla sayýda alt çalýþana sahipse o elemanýn bilgisi döndürülmüþtür.
Fonksiyonun çýkýþýnda sonuc deðiþkeni NULL veya max_sayi 0 olarak çýkarsa alt eleman sayisi en çok olan eleman hesaplanamadý der. Çünkü ya son seviye girilmiþtir ya da eleman olmayan
bir seviye girilmiþtir.
Ardýndan ilk elemandan baþlanarak bütün aðaç recursive olan toplam_yas_maas fonksiyonu ile  gezilerek toplam maaþ ve toplam yaþ deðerleri hesaplanmýþtýr ve ekrana yazdýrýlmýþtýr.
Ayný fonksiyonda hem toplam yas hem toplam maasý hesaplamak için fonksiyon yas bilgisini return etmiþtir,toplam maas da fonksiyona adresi gönderilen float bir parametre ile hesaplanmýþtýr.
Her seviyede kaç eleman olduðunu tutan eleman_sayisi dizisi yardýmýyla toplam eleman sayýsý hesaplanmýþ ve toplam yaþ deðeri toplam eleman sayýsýna bölünerek 
þirketteki elemanlarýn ortalama yaþý hesaplanýp ekrana yazdýrýlmýþtýr.
*/
typedef struct personel{//personel bilgileri tutan struct
	char isim[2];
	int yas;
	float maas;
	struct personel *sol;
	struct personel *sag;
}personel;
personel* personelekle(char isim[2],int yas,float maas,personel **mudur){// bilgileri gönderilen elemani listeye ekleyen fonksiyon. bilgi olarak o elemanýn hangi elemana baðlanacaðýný da mudur pointerý ile alýyor.

	personel *new_node=(personel*)malloc(sizeof(personel));
	new_node->yas=yas;
	new_node->maas=maas;
	strcpy(new_node->isim,isim);
	new_node->sol=NULL;
	new_node->sag=NULL;
	if((*mudur)->sol==NULL){//müdürün altýnda çalýþan herhangi bir eleman var mý diye kontrol saðlýyoruz. yoksa bu elemaný onun altýnda çalýþan ilk eleman yapýyor.
		(*mudur)->sol=new_node;
	}
	else{
		personel *tmp=(*mudur)->sol;//eleman varsa onun altýnda çalýþan elemanýn saðýna baðlýyor.
		while(tmp->sag!=NULL){
			tmp=tmp->sag;
		}
		tmp->sag=new_node;
	}
	return new_node;// bu new_node ý döndürüyor
}
int seviye_sayisi(personel *n, int seviye){// listenin kaç seviyeden oluþtuðunu bulan fonksiyon
	static int enyuksek=0;//enyuksek diye bir int deðer static türünde çünkü deðiþmesi gerekiyor.
	if(n==NULL){
		if(seviye>enyuksek){// null a vardýðýmýzda o anki seviyeyi þu ana kadar ki en yüksek seviyeden yüksek mi diye kontrol ediyor eðer büyükse enyüksek seviye o anki seviye oluyor.
			enyuksek=seviye;
		}
		return 0;
	}
	seviye_sayisi(n->sol,seviye+1);// eðer sola gönderirse bir seviye aþaðý gönderdiðimiz için seviye+1 i gönderiyoruz. 
	seviye_sayisi(n->sag,seviye);// saða gönderdiðimizde ayný seviyedeki elemaný gönderdiðimiz için seviye gönderiyoruz.
	return enyuksek;// sonuç olarak enyuksek deðerini döndürüyor.
}
void seviye_eleman_sayisi(personel*n,int seviye,int eleman_sayisi[]){// her seviyedeki eleman sayisini bir dizi ile tutuyoruz.
	if(n==NULL){
		return;
	}
	seviye_eleman_sayisi(n->sol,seviye+1,eleman_sayisi);// seviye_sayisi fonksiyonu gibi sola gönderdiðimizde seviye +1 saða gönderdiðimizde seviye deðiþkenini gönderiyoruz.
	seviye_eleman_sayisi(n->sag,seviye,eleman_sayisi);
	eleman_sayisi[seviye]++;// eleman_seviyesinin seviye indisindeki elemanin deðerini bir artýrýyor.
}
personel *personel_ara(personel* n,char isim[2]){// verilen personelin adresini tutmak icin kullaniliyor. asýl sebebi eleman eklerken o elemanýn müdürdünün adresini bulmak.
	if(n==NULL){// NULL olursa çýkýyor
		return NULL;
	}
	else if(strcmp(n->isim, isim) == 0){// eðer elemanýn isimi uyuþursa elemanýn adresini döndürüyor. aþaðýda bunlar için kontroller var.
		return n;
	}
	if(personel_ara(n->sag,isim)!=NULL){// eðer personel_aranýn  sað tarafý NULL döndürecekse göndermiyor.
		return personel_ara(n->sag,isim);
	}
	
	else if(personel_ara(n->sol,isim)!=NULL)// personel_aranin sol tarafý NULL döndürecekse göndermiyor. Bu sayede doðru elemaný bulmuþ oluyoruz.
	{
		return personel_ara(n->sol,isim);
	}
	
}

int kisicalisansayisi(personel* n){// gönderilen elemanýn altýnda çalisan eleman sayisini bulan fonksiyon
    if (n==NULL)
        return 0;

    int toplam=0;// eleman sayisini bulan deðiþken
    personel* tmp=n->sol;

    
    while (tmp!=NULL) {// Sol alt dal boyunca tüm sað zincirleri dolaþýr
        toplam+=1+kisicalisansayisi(tmp); // bu çalýþan + onun alt çalýþanlarýnu toplar
        tmp=tmp->sag;
    }

    return toplam;
}

personel* en_cok_calisan_olan(personel *n, int seviye, int aranan_seviye, personel **en_cok, int *max_sayi) {//belli seviyedeki en çok alt çalisaný olan elemanýn adresini kisicalisansayisi fonksiyonu yardýmýyla bulur.
    if (n==NULL){
		return NULL;
	}
    if (seviye==aranan_seviye) {//o anki seviye aranan seviyeyse kisicalisansayisi fonksiyonunu göndererek elemanýn alt çalisan sayisini bulur.
        int calisan_sayisi=kisicalisansayisi(n);  
        if (calisan_sayisi>*max_sayi) {// eðer altçalisan sayisi mevcuttaki max_sayidan büyükse max_sayi o elemanýn çalisan sayisi olur.fonksiyonun döndürdüðü en_cok ise o elemanýn adresi olur.
            *max_sayi=calisan_sayisi;
            *en_cok=n;
        }
    }

    en_cok_calisan_olan(n->sol, seviye+1, aranan_seviye, en_cok, max_sayi);//sola giderekn seviye+1 gönderilir.
    en_cok_calisan_olan(n->sag, seviye, aranan_seviye, en_cok, max_sayi);//saða giderken seviye gönderilir.

    return *en_cok;
}
float toplam_yas_maas(personel *n,float *maas){//tüm aðacý gezerek toplam yas ve toplam maasý bulan fonksiyon.ikisini tek fonksiyonda bulmak için return ile yasý, parametre ile de maasý bulur.
	if(n==NULL){
		return 0;
	}
	*maas+=n->maas;//n deðeri NULL dan farklýysa elemanýn maasýný maas deðiþkenine ekler.
	
	int sol_yas=toplam_yas_maas(n->sol,maas);
	int sag_yas=toplam_yas_maas(n->sag,maas);
	return n->yas+sol_yas+sag_yas;//mevcut elemanýn yasý+ saðdaki ve soldaki elemanlarýn yasinin toplamýný döndürür.
}

int main(){
	FILE *dosya = fopen("veri.txt", "r");//dosya açma iþlemi
    if (dosya == NULL) {// dosya açýlamazsa diye kontrol.
        printf("Dosya açýlamadý.\n");
        return 1;
    }
    int N;// eleman sayisi
    fscanf(dosya, "%d", &N);// eleman saysisini dosyanýn ilk satýrýndan okur.
	int i;
	char isim[2];//elemanýn ismini tutar.
	int yas;
	float maas;
	personel *patron=NULL;
	char mudur[2];// elemanýn baðlý olduðu elemaný tutar.
	personel* tmp;
	for(i=0;i<N;i++){
		fscanf(dosya, "%s %d %f %s", isim, &yas, &maas, mudur);//dosyadan eleman ismi,yasý,maasý ve müdürü okunur.
		if(i==0){// ilk eleman eklenirken personel_ekle kullanýlmaz
			patron = (personel*)malloc(sizeof(personel));
			strcpy(patron->isim,isim);
			patron->yas=yas;
			patron->maas=maas;
			patron->sol=NULL;
			patron->sag=NULL;
		}
		else{// ilk eleman deðilse
			tmp=personel_ara(patron,mudur);//elemanýn müdürünün adresi personelekle fonksiyonu için bulunur.
			personelekle(isim,yas,maas,&tmp);//personel ekleye bilgiler gönderilerek eleman eklenir.
		}
	}
	
	int seviye=seviye_sayisi(patron,0);// listenin seviye sayisi
	printf("Seviye sayisi:%d",seviye);
	int *eleman_sayisi;// her seviyedeki eleman sayisini tutan dizi.
	eleman_sayisi=(int*)calloc(seviye,sizeof(int));
	seviye_eleman_sayisi(patron,0,eleman_sayisi);// her seviyedeki eleman sayisini diziye kaydetmek icin fonksiyon gönderilir.
	for(i=0;i<seviye;i++) {// her seviyedeki eleman sayisi yazdirilir.
    	printf("\n%d. seviyedeki eleman sayisi = %d", i+1, eleman_sayisi[i]);
	}
	int k;
	printf("\nKacinci saeviyedeki en fazla alt calisana sahip kisiyi aradiginizi giriniz:");
	scanf("%d",&k);

	personel *en_cok = NULL;
	int max_sayi = -1;
	personel* sonuc = en_cok_calisan_olan(patron,1,k,&en_cok,&max_sayi);// girilen seviyedkei en fazla alt çalisana sahip elemaný bulur.
	if (sonuc != NULL&&max_sayi!=0) {// eðer olmayan bir seviye veya hiçbir elemanýn alt calisaný olmayan bir seviye ise yazdýrýlmaz.
    	printf("\n%s isimli personel %d. seviyede en cok alt calisani (%d) olan kisidir.", sonuc->isim,k, max_sayi);
	}
	else{
		printf("en fazla alt calisana sahip eleman hesaplanamadi.");
	}
	float toplam_maas=0;
	float toplam_yas=toplam_yas_maas(patron,&toplam_maas);// toplam yasi  return ile, toplam maaþý parametre ile bulur.
	printf("\ntoplam yas=%.0f",toplam_yas);
	float toplam_eleman_sayisi=0;
	
	for(i=0;i<seviye;i++){
		toplam_eleman_sayisi+=eleman_sayisi[i];// toplam eleman sayisini her seviyedeki eleman sayisini kullanarak bulur.
	}
	float ortalama=toplam_yas/toplam_eleman_sayisi;// tüm elemanlarýn yas ortalamasýnu bulur.
	printf("\nyas ortalamasi=%.2f",ortalama);
	printf("\ntoplam calisan sayisi=%.0f",toplam_eleman_sayisi);
	printf("\ntoplam maas=%.2f",toplam_maas);
	
	return 0;
}








