// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "bismillah.generated.h"

UCLASS()
class DENEMEBISMILLAH_API Abismillah : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	Abismillah();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UFUNCTION(BlueprintCallable, Category = "bismillah")
	void myFunction(int a);

	UFUNCTION(BlueprintCallable, Category = "bismillah")
	int myFunction2(int a);
	UFUNCTION(BlueprintCallable, Category = "bismillah")
	void carpma(int a, int b);
	UFUNCTION(BlueprintCallable, Category = "bismillah")
	void toplama(int a, int b);
	UFUNCTION(BlueprintCallable, Category = "bismillah")
	void cikarma(int a, int b);
	UFUNCTION(BlueprintCallable, Category = "bismillah")
	void sonuc(int GelenSonuc, FString IslemAdi);
	

	void Myfunction_Implementation();


};
