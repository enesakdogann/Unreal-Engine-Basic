#include "MyActor4.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

AMyActor4::AMyActor4()
{
    PrimaryActorTick.bCanEverTick = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(RootComponent);

    BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
    BoxComponent->SetupAttachment(RootComponent);

    BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AMyActor4::OnOverlapBegin);
}

void AMyActor4::BeginPlay()
{
    Super::BeginPlay();
}

void AMyActor4::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    // 1. Çarpan şey var mı ve ben değil miyim?
    if (OtherActor && (OtherActor != this))
    {
        // 2. KONUMLARI AL
        FVector MyLoc = GetActorLocation();
        FVector OtherLoc = OtherActor->GetActorLocation();

        // 3. YÖNÜ HESAPLA (Çarpandan bana doğru)
        FVector PushDirection = MyLoc - OtherLoc;

        // --- KRİTİK NOKTA: Z'Yİ SIFIRLA ---
        PushDirection.Z = 0.0f; // Bu satır sayesinde yukarı-aşağı hareket iptal olur!

        // 4. YÖNÜ NORMALIZE ET (Hızdan bağımsız saf yön)
        if (!PushDirection.IsNearlyZero()) // Eğer tam üst üste değillerse
        {
            PushDirection.Normalize();

            // 5. İTME MESAFESİ (Kaç birim ileri gitsin?)
            float PushDistance = 50.0f; 
            
            // 6. YENİ KONUMU HESAPLA VE ATA
            FVector NewLoc = MyLoc + (PushDirection * PushDistance);
            
            // Aktörü yeni yerine taşı (Z'si değişmeden kalır)
            SetActorLocation(NewLoc);
        }
    }
}
void AMyActor4::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // if (bIsMagnetActive && TargetActor)
    // {
    //     FVector CurrentLocation = GetActorLocation();
    //     FVector TargetLocation = TargetActor->GetActorLocation();
    //
    //     float Distance = FVector::Dist(CurrentLocation, TargetLocation);
    //
    //     FVector Direction = (TargetLocation - CurrentLocation);
    //     Direction.Normalize();
    //
    //     if (Distance > 150.0f)
    //     {
    //         FVector NewLocation = CurrentLocation + (Direction * MagnetStrength * DeltaTime);
    //         SetActorLocation(NewLocation);
    //     }
    //     else if (Distance < 100.0f)
    //     {
    //         FVector NewLocation = CurrentLocation - (Direction * MagnetStrength * DeltaTime);
    //         SetActorLocation(NewLocation);
    //     }
    // }
}