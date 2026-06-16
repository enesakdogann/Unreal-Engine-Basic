// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyMeshActor3.generated.h"
class UStaticMeshComponent;
class UBoxComponent;
class USceneComponent;


UCLASS()
class DENEMEBISMILLAH_API AMyMeshActor3 : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyMeshActor3();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USceneComponent* SceneRoot;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* MeshComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* BoxComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* BoxComponent2;
private:
	bool bIsDoorBusy = false;

	
	UPrimitiveComponent* ActiveBox = nullptr;
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	   bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()

void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,

UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	

	// Konum (Location) yerine Rotasyon (Rotation) isimlendirmesi kullanalım
	FRotator TargetRotation;
	FRotator InitialRotation;

	UPROPERTY(EditAnywhere, Category = "Door Settings")
	float OpenAngle = -90.0f; 

	UPROPERTY(EditAnywhere, Category = "Door Settings")
	float InterpSpeed = 4.0f; 

	UPROPERTY(EditAnywhere, Category = "Door Settings")
	bool bIsOpening = false;
};
