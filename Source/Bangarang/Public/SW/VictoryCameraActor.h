#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraActor.h"
#include "VictoryCameraActor.generated.h"

class USpringArmComponent;
class USceneCaptureComponent2D;
class AMW_Character;

UCLASS()
class BANGARANG_API AVictoryCameraActor : public ACameraActor
{
	GENERATED_BODY()

public:
	AVictoryCameraActor();

	void SetTarget(AMW_Character* InTarget, const FRotator& RelativeRotation, float ArmLength);
	void SetRenderTarget(UTextureRenderTarget2D* RenderTarget);

protected:
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY()
	TObjectPtr<AMW_Character> Target;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USceneCaptureComponent2D> SceneCapture;
};