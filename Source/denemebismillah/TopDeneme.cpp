// Fill out your copyright notice in the Description page of Project Settings.


#include "TopDeneme.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"	


// Sets default values
ATopDeneme::ATopDeneme()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->SetupAttachment(RootComponent);
	BoxComponent->SetBoxExtent(FVector(60.f, 60.f, 60.f)); // Boyutunu buradan ayarla

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ATopDeneme::OnOverlapBegin);

}

// Called when the game starts or when spawned
void ATopDeneme::BeginPlay()
{
	Super::BeginPlay();
	
}
void ATopDeneme::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && (OtherActor != this))
	{
		FVector MyLoc = GetActorLocation();
		FVector OtherLoc = OtherActor->GetActorLocation();

		// 1. YÖNÜ BUL (Çarpandan bana doğru)
		FVector Direction = MyLoc - OtherLoc;
		Direction.Z = 0.0f; // Havaya uçmasın, yerde kalsın

		if (!Direction.IsNearlyZero())
		{
			Direction.Normalize();

			// 2. SET WORLD ROTATION (O yöne dön)
			// Küpün yüzünü gideceği tarafa çeviriyoruz
			SetActorRotation(Direction.Rotation());
            
			// 3. MESAFE (50 birim ileri fırlat)
			FVector NewLoc = MyLoc + (Direction * 50.0f);
			SetActorLocation(NewLoc);
		}
	}
		
}

// Called every frame
void ATopDeneme::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

