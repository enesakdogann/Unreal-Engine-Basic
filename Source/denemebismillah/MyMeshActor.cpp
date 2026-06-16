#include "MyMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/Engine.h"
#include "Kismet/KismetMathLibrary.h" // Rotasyon hesaplarý için ekledik

AMyMeshActor::AMyMeshActor()
{
    // Kapý animasyonu için Tick'i true yapýyoruz
    PrimaryActorTick.bCanEverTick = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(SceneRoot);

    // Kapý genelde fizik simülasyonu açýkken garip davranabilir, 
    // Eðer sadece kodla döndüreceksen bunu false yapmaný öneririm.
    MeshComponent->SetSimulatePhysics(true);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    CollisionXPlus = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionXPlus"));
    CollisionXPlus->SetupAttachment(MeshComponent);

    CollisionXMinus = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionXMinus"));
    CollisionXMinus->SetupAttachment(MeshComponent);

    CollisionYPlus = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionYPlus"));
    CollisionYPlus->SetupAttachment(MeshComponent);

    // Varsayýlan deðerler
    MoveDistance = 100.0f;
    // TargetRotation ve ClosedRotation .h dosyasýnda tanýmlandýðý varsayýldý
}

void AMyMeshActor::BeginPlay()
{
    Super::BeginPlay();

    // Baþlangýç rotasyonunu kaydet (Kapalý hali)
    // .h dosyasýnda FRotator ClosedRotation; ve TargetRotation; eklemeyi unutma
    ClosedRotation = MeshComponent->GetRelativeRotation();
    TargetRotation = ClosedRotation;

    CollisionXPlus->OnComponentBeginOverlap.AddDynamic(this, &AMyMeshActor::OnOverlapBegin);
    CollisionXMinus->OnComponentBeginOverlap.AddDynamic(this, &AMyMeshActor::OnOverlapBegin);
    CollisionYPlus->OnComponentBeginOverlap.AddDynamic(this, &AMyMeshActor::OnOverlapBegin);

    CollisionXPlus->OnComponentEndOverlap.AddDynamic(this, &AMyMeshActor::OnOverlapEnd);
}

void AMyMeshActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Kapýyý yumuþak bir þekilde hedef rotasyona döndür
    FRotator CurrentRotation = MeshComponent->GetRelativeRotation();

    // RInterpTo: Mevcut açýdan hedef açýya belirlediðimiz hýzda yumuþak geçiþ yapar
    FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, 2.0f); // 2.0f hýzdýr

    MeshComponent->SetRelativeRotation(NewRotation);
}

void AMyMeshActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        // Kapýyý açmak için hedef rotasyonu güncelle (90 derece Yaw)
        TargetRotation = ClosedRotation + FRotator(0.0f, 90.0f, 0.0f);

     

        if (OriginalMaterial)
        {
            MeshComponent->SetMaterial(0, OriginalMaterial);
        }
    }
}

void AMyMeshActor::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
}