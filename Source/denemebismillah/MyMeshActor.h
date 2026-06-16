#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyMeshActor.generated.h"

// Forward Declarations
class UStaticMeshComponent;
class UBoxComponent;
class USceneComponent;

UCLASS()
class DENEMEBISMILLAH_API AMyMeshActor : public AActor
{
    GENERATED_BODY()

public:
    AMyMeshActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

private:
    // Bileþenler
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    USceneComponent* SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* MeshComponent;

    // Tetikleyiciler
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UBoxComponent* CollisionXPlus;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UBoxComponent* CollisionXMinus;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UBoxComponent* CollisionYPlus;

    UPROPERTY(EditAnywhere, Category = "Gorsel")
    UMaterialInterface* OriginalMaterial;

    // --- KAPI MANTIÐI DEÐÝÞKENLERÝ ---

    UPROPERTY(EditAnywhere, Category = "Door Settings")
    float OpenAngle = 90.0f; // Kapý kaç derece açýlsýn?

    UPROPERTY(EditAnywhere, Category = "Door Settings")
    float DoorSpeed = 2.0f; // Açýlma hýzý (RInterp hýzý)

    FRotator TargetRotation; // Hedeflenen açý
    FRotator ClosedRotation; // Kapýnýn ilk (kapalý) açýsý

    // Çarpýþma Fonksiyonlarý
    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement", meta = (AllowPrivateAccess = "true"))
    float MoveDistance = 100.0f;
};