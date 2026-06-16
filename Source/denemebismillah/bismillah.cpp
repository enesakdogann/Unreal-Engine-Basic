// Fill out your copyright notice in the Description page of Project Settings.


#include "bismillah.h"
#include <string>
using namespace std;

// Sets default values
Abismillah::Abismillah()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void Abismillah::BeginPlay()
{
    Super::BeginPlay();

}

// Called every frame


void Abismillah::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}
void Abismillah::myFunction(int a)
{
	//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Blue, TEXT("Hello from C++!"));
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("The value of a is: %d"), a));
}

int Abismillah::myFunction2(int a)
{
	
	return a;
}

void Abismillah::Myfunction_Implementation()
{
}

void Abismillah::toplama(int a, int b)
{
   
    string IslemIsmi = "Toplama";
    int Cevap = a + b;

    
    sonuc(Cevap, FString(IslemIsmi.c_str()));
}

void Abismillah::cikarma(int a, int b)
{
    string IslemIsmi = "Cikarma";
    int Cevap = a - b;

    sonuc(Cevap, FString(IslemIsmi.c_str()));
}

void Abismillah::carpma(int a, int b)
{
    string IslemIsmi = "Carpma";
    int Cevap = a * b;

    sonuc(Cevap, FString(IslemIsmi.c_str()));
}


void Abismillah::sonuc(int GelenSonuc, FString IslemAdi)
{
    if (GEngine)
    {
        
        FString Mesaj = FString::Printf(TEXT("%s Isleminin Sonucu: %d"), *IslemAdi, GelenSonuc);

       
        GEngine->AddOnScreenDebugMessage(1, 10.f, FColor::Green, Mesaj);
    }
}