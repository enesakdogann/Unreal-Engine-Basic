#include "TopDeneme2.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h" // Timer kullanmak için şart

ATopDeneme2::ATopDeneme2()
{
	// Tick fonksiyonunun çalışmasına izin veriyoruz
	PrimaryActorTick.bCanEverTick = true;

	// 1. Scene Root oluştur ve ana bileşen yap
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	// 2. Görünür Mesh'i oluştur ve Root'a bağla
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);

	// 3. Çarpışma kutusunu oluştur, Root'a bağla ve boyutunu ayarla
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->SetupAttachment(RootComponent);
	BoxComponent->SetBoxExtent(FVector(60.f, 60.f, 60.f));

	// 4. Çarpışma olayını (Overlap) bizim fonksiyonumuza bağla
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ATopDeneme2::OnOverlapBegin);
}

void ATopDeneme2::BeginPlay()
{
	Super::BeginPlay();
}

void ATopDeneme2::MoveToLocation()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("Basladii MoveToLocation"));
	}
}

void ATopDeneme2::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                 bool bFromSweep, const FHitResult& SweepResult)
{
	// Çarpan şey varsa, ben değilsem ve zaten hareket halinde değilsem başla
	if (OtherActor && (OtherActor != this) && !bIsMoving)
	{
		// 1. Yön Hesapla: (Kendi Konumum - Çarpanın Konumu) = Benden dışarı doğru bir ok
		FVector MyLoc = GetActorLocation();
		FVector OtherLoc = OtherActor->GetActorLocation();
		RunDirection = MyLoc - OtherLoc;
		RunDirection.Z = 0.0f; // Yere paralel kalsın, uçmasın
		RunDirection.Normalize(); // Vektörü 1 birim boyuna getir

		// 2. O yöne bakacak şekilde dön
		SetActorRotation(RunDirection.Rotation());

		// 3. Hareket bayrağını kaldır (Tick artık çalışmaya başlayacak)
		bIsMoving = true;

		// 4. Timer'ı Kur: 3 saniye sonra 'StopMoving' fonksiyonunu çağır
		GetWorldTimerManager().SetTimer(MovementTimerHandle, this, &ATopDeneme2::StopMoving, time_config, false);
		
		// 5. GEngine ile ekrana yeşil mesaj yazdır
		if (GEngine)
		{
			//GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("DOKUNDUN! 3 saniye kaciyorum!"));
			GEngine->AddOnScreenDebugMessage(
		-1,                      // Key: -1 dersen her mesaj yeni bir satırda çıkar
		5.0f,                    // Ekranda kalma süresi (saniye)
		FColor::Cyan,            // Yazı rengi
		FString::Printf(TEXT("Kalan Sure: %f"), time_config) // Değişkeni buraya yazdık
	);
		}
	}
}

void ATopDeneme2::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Eğer bIsMoving doğruysa, her karede bu blok çalışır
	if (bIsMoving)
	{
		RunningTime += DeltaTime;

		// 1. İLERİ GİTME (Yatay Hareket)
		// Mevcut konumunu alıp sadece X ve Y düzleminde ileri itiyoruz
		FVector CurrentLoc = GetActorLocation();
		FVector ForwardMovement = RunDirection * 450.0f * DeltaTime;

		// 2. ZIPLAMA (Dikey Hareket)
		// Sinüs dalgasının sadece pozitif kısmını almak için FMath::Abs kullanıyoruz.
		// Bu sayede küp yere vurup tekrar zıplar (Zıplama yüksekliği: 100 birim)
		float JumpHeight = FMath::Abs(FMath::Sin(RunningTime * 5.0f)) * 100.0f;

		// 3. BİRLEŞTİRME
		// Yeni konum = Mevcut yatay konum + İleri hareket
		FVector NewLocation = CurrentLoc + ForwardMovement;
    
		// Z eksenini başlangıç seviyesine göre değil, zıplama miktarına göre ayarla
		// Not: Eğer başlangıç Z değerini korumak istersen InitialLocation.Z kullanabilirsin
		NewLocation.Z = InitialLocation.Z + JumpHeight;

		// 'true' parametresi sayesinde duvara çarparsa durur
		SetActorLocation(NewLocation, true);
	}
}

void ATopDeneme2::StopMoving()
{
	// 1. Hareket bayrağını indir (Tick artık hareket ettirmez)
	bIsMoving = false;

	// 2. Timer'ı temizle (Hafıza için iyidir)
	GetWorldTimerManager().ClearTimer(MovementTimerHandle);

	// 3. GEngine ile ekrana kırmızı mesaj yazdır
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Yoruldum, durdum."));
	}
}
//duvara vurduğunda dursun