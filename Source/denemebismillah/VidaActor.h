#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VidaActor.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class USceneComponent;


UCLASS()
class DENEMEBISMILLAH_API AVidaActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AVidaActor();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vida Bilesenleri")
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vida Bilesenleri")
	UStaticMeshComponent* VidaMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vida Bilesenleri")
	UBoxComponent* BoxComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vida Ayarlari")
	float DonmeHizi;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vida Ayarlari")
	float VidaHatvesi;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vida Ayarlari")
	bool bSaatYonu;

	// Blueprint'te görebilmemiz için UPROPERTY eklenmiş hali
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vida Ayarlari")
	bool bVidaliyorMu; 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vida Ayarlari")
	float HedefTurSayisi;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vida Bilgisi")
	float AtilanTurSayisi;
	// Küpün düşmeden önceki ilk yerini ve açısını hafızada tutacak olan değişken
	FTransform IlkKupKonumu;
	// Alt tarafta duracak sabit tahta/küp
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vida Bilesenleri")
	UStaticMeshComponent* SabitKup;

	// Sökülünce yere düşecek olan üstteki tahta/küp
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vida Bilesenleri")
	UStaticMeshComponent* DusecekKup;
//deneme
	UFUNCTION()
	void OnVidaOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
							UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
							bool bFromSweep, const FHitResult& SweepResult);
};