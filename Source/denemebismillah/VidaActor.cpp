#include "VidaActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

AVidaActor::AVidaActor()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	VidaMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VidaMeshComponent"));
	VidaMesh->SetupAttachment(RootComponent);

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->SetupAttachment(RootComponent);
	BoxComponent->SetBoxExtent(FVector(20.f, 20.f, 40.f));

	DonmeHizi = 360.0f;  
	VidaHatvesi = 15.0f; 
	bSaatYonu = true;      
	bVidaliyorMu = false;  
	HedefTurSayisi= 5.0f;
	AtilanTurSayisi = 0.0f;
}

void AVidaActor::BeginPlay()
{
	Super::BeginPlay();
	
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AVidaActor::OnVidaOverlapBegin);
}

void AVidaActor::OnVidaOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
									UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
									bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && (OtherActor != this))
	{
		// C++ tarafında otomatik dönmeyi kapattığımız hali (Kontrol Blueprint'te)
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Alana girdin. E veya R'ye bas!"));
		}
	}
}

void AVidaActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	

		if (bVidaliyorMu)
		{
			// 1. Durum: Saat yönünde (ileri) sıkıyoruz ve hedef tura ulaştık mı?
			if (bSaatYonu && AtilanTurSayisi >= HedefTurSayisi)
			{
				bVidaliyorMu = false;             
				AtilanTurSayisi = HedefTurSayisi; 
			}
			// 2. Durum: Saat yönünün tersine (geri) söküyoruz ve tamamen dışarı çıktık mı?
			else if (!bSaatYonu && AtilanTurSayisi <= 0.0f)
			{
				bVidaliyorMu = false;             
				AtilanTurSayisi = 0.0f;            
			}

			// Yukarıdaki if şartları motoru kapatmadıysa burası çalışır
			if (bVidaliyorMu)
			{
				float YonCarpan = bSaatYonu ? 1.0f : -1.0f;
				float DeltaDonus = DonmeHizi * DeltaTime * YonCarpan;
				float DeltaIlerleme = (DeltaDonus / 360.0f) * VidaHatvesi;

				// Fiziksel dönüş ve ilerlemeyi uygula
				AddActorLocalRotation(FRotator(0.f, DeltaDonus, 0.f));
				AddActorLocalOffset(FVector(0.f, 0.f, DeltaIlerleme));

				// Tur sayacını güncelle
				AtilanTurSayisi += (DeltaDonus / 360.0f);
			}

			
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Cyan, FString::Printf(TEXT("Atilan Tur: %.2f / %.2f"), AtilanTurSayisi, HedefTurSayisi));
			}
		} 
	}