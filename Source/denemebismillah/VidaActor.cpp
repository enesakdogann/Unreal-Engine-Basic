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
	SabitKup = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SabitKup"));
	SabitKup->SetupAttachment(RootComponent);

	// 5. Düşecek Küpü oluştur ve köke bağla
	DusecekKup = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DusecekKup"));
	DusecekKup->SetupAttachment(RootComponent);
	
	// Başlangıçta düşecek küpün fiziğini güvenlik amacıyla kodla kapatıyoruz (Havada asılı kalsın)
	DusecekKup->SetSimulatePhysics(false);

	DonmeHizi = 360.0f;  
	VidaHatvesi = 15.0f; 
	bSaatYonu = true;      
	bVidaliyorMu = false;  
	HedefTurSayisi= 5.0f;
	
}

void AVidaActor::BeginPlay()
{
	Super::BeginPlay();
	AtilanTurSayisi = HedefTurSayisi;
	if (DusecekKup)
	{
		// Küpün başlangıçtaki pozisyonunu, dönüşünü ve boyutunu (Transform) hafızaya al
		IlkKupKonumu = DusecekKup->GetRelativeTransform();
	}
	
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
        // E tuşu (true) = Yukarı çık/Sökül (-1 çarpan), R tuşu (false) = Aşağı in/Sıkıl (+1 çarpan)
        float YonCarpan = bSaatYonu ? -1.0f : 1.0f; 
        float DeltaDonus = DonmeHizi * DeltaTime * YonCarpan;
    
        float GelecekTur = AtilanTurSayisi + (DeltaDonus / 360.0f);

        // 1. DURUM: E Tuşuna basıyoruz (Yukarı çıkıyoruz) ve tamamen söküldü mü (0'a ulaştı mı)?
        if (bSaatYonu && GelecekTur <= 0.0f)
        {
            DeltaDonus = (0.0f - AtilanTurSayisi) * 360.0f; 
            AtilanTurSayisi = 0.0f;
            bVidaliyorMu = false;

            // --- KÜPÜ DÜŞÜRME ---
            if (DusecekKup)
            {
                DusecekKup->SetSimulatePhysics(true);
            }
        }
        // 2. DURUM: R Tuşuna basıyoruz (Aşağı iniyoruz) ve sonuna kadar sıkıldı mı (Hedefe ulaştı mı)?
        else if (!bSaatYonu && GelecekTur >= HedefTurSayisi)
        {
            DeltaDonus = (HedefTurSayisi - AtilanTurSayisi) * 360.0f; 
            AtilanTurSayisi = HedefTurSayisi;
            bVidaliyorMu = false;

            // --- KÜPÜ ESKİ YERİNE GERİ ÇEKME (RESET) ---
            if (DusecekKup)
            {
                // 1. Fiziğini kapat (yerçekimini durdur)
                DusecekKup->SetSimulatePhysics(false);
                
                // 2. Düşerken koptuğu için, onu zorla tekrar RootComponent'e (Vidaya) bağla
                DusecekKup->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
                
                // 3. Oyunun başında hafızaya aldığımız o ilk koordinatlarına ışınla
                DusecekKup->SetRelativeTransform(IlkKupKonumu);
            }
        }
        else
        {
            AtilanTurSayisi = GelecekTur;
        }

        // Sadece vida mesh'ini kendi ekseninde döndür
        VidaMesh->AddLocalRotation(FRotator(0.f, DeltaDonus, 0.f));
    
        float DeltaIlerleme = -(DeltaDonus / 360.0f) * VidaHatvesi;
        VidaMesh->AddLocalOffset(FVector(0.f, 0.f, DeltaIlerleme));

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Cyan, FString::Printf(TEXT("Mevcut Tur: %.2f / %.2f"), AtilanTurSayisi, HedefTurSayisi));
        }
    }
}