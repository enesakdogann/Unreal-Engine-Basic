#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TopDeneme2.generated.h"


class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class DENEMEBISMILLAH_API ATopDeneme2 : public AActor
{
	GENERATED_BODY()
	
public:	
	
	ATopDeneme2();

protected:
	
	virtual void BeginPlay() override;

public:	
	
	virtual void Tick(float DeltaTime) override;

	
	UPROPERTY(VisibleAnywhere)
	USceneComponent* SceneRoot; 

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* MeshComponent; 

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* BoxComponent; 

	
	bool bIsMoving = false;        
	FVector RunDirection;          
	FTimerHandle MovementTimerHandle; 

	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "Top Deneme")
	void MoveToLocation();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Top Deneme")
	float time_config;
	
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
						bool bFromSweep, const FHitResult& SweepResult);

	
	void StopMoving();
	float RunningTime = 0.0f;
	FVector InitialLocation;
};
//duvara vurduğunda dursun