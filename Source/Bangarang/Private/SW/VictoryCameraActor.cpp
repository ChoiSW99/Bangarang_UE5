#include "SW/VictoryCameraActor.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "MW/MW_Character.h"

AVictoryCameraActor::AVictoryCameraActor()
{
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 400.f;
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 5.f;

	SceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCapture"));
	SceneCapture->SetupAttachment(SpringArm);
	SceneCapture->bCaptureEveryFrame = true;
	SceneCapture->bCaptureOnMovement = true;
	SceneCapture->FOVAngle = 90.f;
	SceneCapture->ProjectionType = ECameraProjectionMode::Perspective;
	SceneCapture->CaptureSource = ESceneCaptureSource::SCS_SceneColorHDR; // HDR로 변경
	// 조명 및 포스트 프로세싱 캡처 활성화
	SceneCapture->bEnableClipPlane = false;
	SceneCapture->ShowFlags.SetLighting(true);
	SceneCapture->ShowFlags.SetPostProcessing(true);
	SceneCapture->ShowFlags.SetAtmosphere(true);
	SceneCapture->ShowFlags.SetFog(true);
}

void AVictoryCameraActor::SetTarget(AMW_Character* InTarget, const FRotator& RelativeRotation, float ArmLength)
{
	Target = InTarget;
	SpringArm->SetRelativeRotation(RelativeRotation);
	SpringArm->TargetArmLength = ArmLength;
}

void AVictoryCameraActor::SetRenderTarget(UTextureRenderTarget2D* RenderTarget)
{
	if (SceneCapture)
	{
		SceneCapture->TextureTarget = RenderTarget;
		SceneCapture->bCaptureEveryFrame = true; // 캡처 활성화 확인
		UE_LOG(LogTemp, Log, TEXT("AVictoryCameraActor::SetRenderTarget: 렌더 타겟 설정 완료"));
	}
}

void AVictoryCameraActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Target)
	{
		FVector TargetLocation = Target->GetActorLocation() + FVector(0.f, 0.f, 100.f);
		SetActorLocation(TargetLocation);
	}
}