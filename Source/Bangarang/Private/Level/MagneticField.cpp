#include "Level/MagneticField.h"

#include "Bangarang.h"
#include "EngineUtils.h"
#include "Components/DecalComponent.h"
#include "Engine/StaticMeshActor.h"
#include "Net/UnrealNetwork.h"

// decal size는 cm기준
// cylinder scale은 m 기준

AMagneticField::AMagneticField()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    // 데칼 컴포넌트 설정
    MagneticFieldDecal = CreateDefaultSubobject<UDecalComponent>(TEXT("MagneticFieldDecal"));
    SetRootComponent(MagneticFieldDecal);
    MagneticFieldDecal->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f)); // 바닥에 투영
    MagneticFieldDecal->SetFadeScreenSize(0.0f); // 페이딩 비활성화

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> DecalMaterialFinder(TEXT("/Game/SW/MagneticField/Mat_MagneticField_Decal.Mat_MagneticField_Decal"));
    if (DecalMaterialFinder.Succeeded())
    {
        DefaultDecalMaterial = DecalMaterialFinder.Object;
    }

    FieldCylinder = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FieldCylinder"));
    SetRootComponent(MagneticFieldDecal);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> FieldCylinderFinder(TEXT("/Game/SW/MagneticField/SM_MagneticFieldCylinder.SM_MagneticFieldCylinder"));
    if (FieldCylinderFinder.Succeeded())
    {
        FieldCylinder->SetStaticMesh(FieldCylinderFinder.Object);
    }
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MI_MagneticFieldCylinderFinder(TEXT("/Game/SW/MagneticField/MI_MagneticFieldCylinder.MI_MagneticFieldCylinder"));
    if (MI_MagneticFieldCylinderFinder.Succeeded())
    {
        FieldCylinder->SetMaterial(0, MI_MagneticFieldCylinderFinder.Object); 
    }

    // 실린더 초기 스케일 설정 (기본 반지름에 맞게)
    FieldCylinder->SetRelativeScale3D(FVector(1.f, 1.f, 1.f)); // 초기 스케일
    FieldCylinder->SetCollisionEnabled(ECollisionEnabled::NoCollision); // 충돌 비활성화
}

void AMagneticField::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AMagneticField, CurrentRadius);
    DOREPLIFETIME(AMagneticField, CurrentCenter);
    DOREPLIFETIME(AMagneticField, TargetRadius);
    DOREPLIFETIME(AMagneticField, TargetCenter);
    DOREPLIFETIME(AMagneticField, bIsShrinking);
}

void AMagneticField::BeginPlay()
{
    Super::BeginPlay();

    if (MagneticFieldDecal && DefaultDecalMaterial)
    {
        MagneticFieldDecalMat = UMaterialInstanceDynamic::Create(DefaultDecalMaterial, this);
        MagneticFieldDecal->SetDecalMaterial(MagneticFieldDecalMat);
        MagneticFieldDecalMat->SetVectorParameterValue(TEXT("CurrentBaseColor"), FVector(0.45f, 0.02f, 0.f));
        MagneticFieldDecalMat->SetScalarParameterValue(TEXT("CurrentEdgeThickness"), CurrentEdgeThickness);

        MagneticFieldDecalMat->SetVectorParameterValue(TEXT("TargetBaseColor"), FVector(0.94f,0.75f,0.25f));//FVector(0.f, 1.f, 0.f));
        MagneticFieldDecalMat->SetScalarParameterValue(TEXT("TargetEdgeThickness"), TargetEdgeThickness);
        
        // 초기 맵 크기 설정 (맵 크기에 따라 조정 필요)
        StartRadius = MagneticFieldDecal->DecalSize.Y; // 맵 반지름 (예: 10,000 언리얼 유닛, 100m)
        StartCenter = GetActorLocation();
        CurrentRadius = StartRadius; // 맵 반지름 (예: 10,000 언리얼 유닛(cm) == 100m)
        CurrentCenter = StartCenter;
        TargetRadius = StartRadius;
        TargetCenter = StartCenter;
        
        MagneticFieldDecalMat->SetScalarParameterValue(TEXT("CurrentRadius"), CurrentRadius);
        MagneticFieldDecalMat->SetVectorParameterValue(TEXT("CurrentCenter"), FVector(CurrentCenter.X, CurrentCenter.Y, 0.f));

        MagneticFieldDecalMat->SetScalarParameterValue(TEXT("TargetRadius"), TargetRadius);
        MagneticFieldDecalMat->SetVectorParameterValue(TEXT("TargetCenter"), FVector(TargetCenter.X, TargetCenter.Y, 0.f));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("No Decal Material assigned!"));
    }

    if (FieldCylinder && MagneticFieldDecal)
    {
        CylinderDynMat = FieldCylinder->CreateAndSetMaterialInstanceDynamic(0); // 동적 머티리얼로 생성
        if (CylinderDynMat)
        {
            CylinderDynMat->SetScalarParameterValue(TEXT("UTiling"), InitialUTiling);
            CylinderDynMat->SetScalarParameterValue(TEXT("VTiling"), InitialVTiling);
        }

        InitialRadius = MagneticFieldDecal->DecalSize.Y; // 8000.f
        UpdateFieldCylinder();
    }
}

void AMagneticField::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (HasAuthority())
    {
        if (bIsShrinking)
        {
            ShrinkElapsedTime += DeltaTime;
            float Alpha = FMath::Clamp(ShrinkElapsedTime / ShrinkDuration, 0.f, 1.f);
            float SmoothedAlpha = FMath::SmoothStep(0.0f, 1.0f, Alpha);
            CurrentRadius = FMath::Lerp(StartRadius, TargetRadius, SmoothedAlpha);
            CurrentCenter = FMath::Lerp(StartCenter, TargetCenter, SmoothedAlpha);

            onFieldUpdate.Broadcast();

            if (Alpha >= 1.f)
            {
                bIsShrinking = false;
                StopStaticMeshActorDestroy();
            }
        }
    }

    if (MagneticFieldDecalMat)
    {
        MagneticFieldDecalMat->SetScalarParameterValue(TEXT("CurrentRadius"), CurrentRadius);
        MagneticFieldDecalMat->SetVectorParameterValue(TEXT("CurrentCenter"), FVector(CurrentCenter.X, CurrentCenter.Y, 0.f));
    }

    UpdateFieldCylinder(); // 실린더 업데이트
}

void AMagneticField::UpdateTarget(float newRadius, FVector newCenter)
{
    TargetRadius = newRadius;
    TargetCenter = newCenter;
    
    MagneticFieldDecalMat->SetScalarParameterValue(TEXT("TargetRadius"), TargetRadius);
    MagneticFieldDecalMat->SetVectorParameterValue(TEXT("TargetCenter"), FVector(TargetCenter.X, TargetCenter.Y, 0.f));

    if (bDrawDebug)
    {
        DrawDebugCircle(GetWorld(), TargetCenter, TargetRadius, 128, FColor::Red, true, -1, 10, 20.f, FVector::XAxisVector, FVector::YAxisVector, false); // 원 그리기
    }

    UpdateFieldCylinder();
}

void AMagneticField::StartShrink(float Duration)
{
    bIsShrinking = true;
    
    StartRadius = CurrentRadius;
    StartCenter = CurrentCenter;

    ShrinkDuration = Duration;
    ShrinkElapsedTime = 0.f;
    
    StartStaticMeshActorDestroy();
}

void AMagneticField::UpdateMagneticField()
{
    if (!MagneticFieldDecalMat || !MagneticFieldDecal)
    {
        PRINTLOG_CSW_Level(Error, TEXT("!MagneticFieldDecalMat || !MagneticFieldDecal"));
        return;
    }
 
    // 머티리얼 파라미터 설정
    MagneticFieldDecalMat->SetScalarParameterValue(TEXT("CurrentRadius"), CurrentRadius);
    MagneticFieldDecalMat->SetVectorParameterValue(TEXT("CurrentCenter"), FVector(CurrentCenter.X, CurrentCenter.Y, 0.f));
    // PRINTLOG_CSW_Level(Log, TEXT("UpdateMagneticField: Radius=%f, Center=%s"), CurrentRadius, *CurrentCenter.ToString());
}

// UV
// 150 : 20 일 때 12 : 2
void AMagneticField::UpdateFieldCylinder()
{
    if (!FieldCylinder || !CylinderDynMat) return;
 
    FieldCylinder->SetRelativeLocation(FVector(CurrentCenter.X, CurrentCenter.Y, 0.f));

    float baseSize = 50.f;
    float scale = CurrentRadius / baseSize; // CurrentRadius는 cm기준 but, cylinder의 scale은 m기준+반지름 기준이므로, 50으로 나눈다
    FieldCylinder->SetRelativeScale3D(FVector(scale, scale, FieldCylinderZScale));

    // UV Tiling(육각형 비율 맞춰주기 위함) - 머티리얼 파라미터 수정
    float UTiling = ( CurrentRadius / InitialRadius ) * InitialUTiling;
    //float VTiling = (CurrentRadius / InitialRadius) * InitialVTiling;

    UTiling = FMath::Max(UTiling, 0.01f);
    //VTiling = FMath::Max(VTiling, 0.01f);
    CylinderDynMat->SetScalarParameterValue(TEXT("UTiling"), UTiling);
    CylinderDynMat->SetScalarParameterValue(TEXT("VTiling"), InitialVTiling);
    //PRINTLOG_CSW_Level(Log, TEXT("Utiling=%f, VTiling=%f, scale = %f"), UTiling, InitialVTiling, scale);
    if (bDrawDebug) // 디버그용 실린더
    {
       // DrawDebugCylinder(GetWorld(), CurrentCenter, CurrentCenter + FVector(0, 0, 1000), CurrentRadius, 32, FColor::Blue, false, -1.f, 10);
    }
}

void AMagneticField::OnRep_TargetCenter()
{
    if (MagneticFieldDecalMat)
    {
        MagneticFieldDecalMat->SetVectorParameterValue(TEXT("TargetCenter"), FVector(TargetCenter.X, TargetCenter.Y, 0.f));
    }
    UpdateFieldCylinder();
}

void AMagneticField::OnRep_TargetRadius()
{
    if (MagneticFieldDecalMat)
    {
        MagneticFieldDecalMat->SetScalarParameterValue(TEXT("TargetRadius"), TargetRadius);
        UE_LOG(LogTemp, Log, TEXT("Role=%s: OnRep_TargetRadius called, TargetRadius=%f"), 
            *UEnum::GetValueAsString(GetLocalRole()), TargetRadius);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Role=%s: MagneticFieldDecalMat is null in OnRep_TargetRadius"), 
            *UEnum::GetValueAsString(GetLocalRole()));
    }
    UpdateFieldCylinder();
}

// ------- 맵 요소 제거 -----------

void AMagneticField::StartStaticMeshActorDestroy()
{
    GetWorldTimerManager().SetTimer(MapElementDestroyTimerHandle,
        this, &AMagneticField::StaticMeshActorDestroy, MapElementDestoryInterval, true);
}

void AMagneticField::StopStaticMeshActorDestroy()
{
    GetWorldTimerManager().ClearTimer(MapElementDestroyTimerHandle);
}
void AMagneticField::StaticMeshActorDestroy()
{
    if (!HasAuthority()) return;
    
    int32 destroyCount = 0;

    for (TActorIterator<AStaticMeshActor> it(GetWorld()); it; ++it)
    {
        AStaticMeshActor* meshActor = *it;

        FBox BoundingBox = meshActor->GetComponentsBoundingBox();

        // 꼭짓점 가져오기
        UE::Math::TVector<double> Vertices[8];
        BoundingBox.GetVertices(Vertices);

        bool bAllOutside = true;
        for (int i = 0; i < 8; ++i)
        {
            FVector Corner(Vertices[i]); // FVector3d → FVector
            float DistSq = FVector::DistSquared(Corner, CurrentCenter);
            if (DistSq <= CurrentRadius * CurrentRadius)
            {
                bAllOutside = false;
                break;
            }
        }

        if (bAllOutside)
        {
            meshActor->Destroy();
            ++destroyCount;

            if (destroyCount >= MaxMapElementDestoryPerUpdate)
                break;
        }
    }
}
