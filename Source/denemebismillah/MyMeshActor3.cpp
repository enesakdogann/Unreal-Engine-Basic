#include "MyMeshActor3.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

AMyMeshActor3::AMyMeshActor3()
{
    PrimaryActorTick.bCanEverTick = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot")); 
    RootComponent = SceneRoot;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));   
    MeshComponent->SetupAttachment(SceneRoot);
    
    BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BOX"));   
    BoxComponent->SetupAttachment(MeshComponent);
    BoxComponent2 = CreateDefaultSubobject<UBoxComponent>(TEXT("BOX2"));   
    BoxComponent2->SetupAttachment(MeshComponent);
}

void AMyMeshActor3::BeginPlay()
{
    Super::BeginPlay();
    
    // Oyun başındaki rotasyonu (açıyı) kaydet
    InitialRotation = GetActorRotation();
    TargetRotation = InitialRotation;

    if (BoxComponent && BoxComponent2)
    {
    
    
        
        BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AMyMeshActor3::OnOverlapBegin);
        BoxComponent->OnComponentEndOverlap.AddDynamic(this, &AMyMeshActor3::OnOverlapEnd);

        
        BoxComponent2->OnComponentBeginOverlap.AddDynamic(this, &AMyMeshActor3::OnOverlapBegin);
        BoxComponent2->OnComponentEndOverlap.AddDynamic(this, &AMyMeshActor3::OnOverlapEnd);
    }
}

void AMyMeshActor3::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Mevcut rotasyonu al
    FRotator CurrentRotation = GetActorRotation();
    
    // RInterpTo: Rotasyonlar arası yumuşak geçiş
    FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, InterpSpeed);
    
    // Dünyadaki rotasyonu güncelle
    SetActorRotation(NewRotation);
}

void AMyMeshActor3::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        // EĞER KAPI MEŞGUL DEĞİLSE içeri gir
        if (!bIsDoorBusy)
        {
            bIsDoorBusy = true;      // Kapıyı kilitle
            ActiveBox = OverlappedComp; // Kilitleyen kutuyu kaydet

            if (OverlappedComp == BoxComponent2)
            {
                TargetRotation = InitialRotation + FRotator(0.f, -OpenAngle, 0.f);
            }
            else
            {
                TargetRotation = InitialRotation + FRotator(0.f, OpenAngle, 0.f);
            }

            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("acildi"));
        }
    }
}
void AMyMeshActor3::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor != this)
    {
        // Sadece kapıyı açan (ActiveBox) kutudan çıkılıyorsa kilidi aç
        if (OverlappedComp == ActiveBox)
        {
            bIsDoorBusy = false;
            ActiveBox = nullptr; 
            TargetRotation = InitialRotation; // Geri kapat

            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("kapandi"));
        }
    }
}
    