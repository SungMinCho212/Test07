// Fill out your copyright notice in the Description page of Project Settings.


#include "MovePawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerController.h"


AMovePawn::AMovePawn()
{
    PrimaryActorTick.bCanEverTick = true;

    
    Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));

    Capsule->InitCapsuleSize(42.f, 96.f);

    Capsule->SetSimulatePhysics(false);

    Capsule->SetEnableGravity(false);

    Capsule->SetCollisionProfileName(TEXT("Pawn"));

    SetRootComponent(Capsule);

    
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));

    Mesh->SetupAttachment(Capsule);

    Mesh->SetSimulatePhysics(false);

    Mesh->SetEnableGravity(false);

    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    Mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    

    Mesh->SetRelativeLocation(FVector(0.f, 0.f, -90.f));

    Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f)); 

    
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));

    SpringArm->SetupAttachment(Capsule);

    SpringArm->TargetArmLength = 300.f;

    SpringArm->bDoCollisionTest = true;

    SpringArm->bUsePawnControlRotation = false; // 컨트롤러 회전 미사용(직접 회전할 것)

    SpringArm->SetRelativeLocation(FVector(0.f, 0.f, 60.f));


    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));

    Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

    Camera->bUsePawnControlRotation = false;

}

// Called when the game starts or when spawned
void AMovePawn::BeginPlay()
{
	Super::BeginPlay();
    
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (ULocalPlayer* LP = PC->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (IMC_Default)
                {
                    Subsystem->AddMappingContext(IMC_Default, 0);
                }
            }
        }

        
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }
}
void AMovePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (IA_Move)
        {
            EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AMovePawn::OnMove);
            EIC->BindAction(IA_Move, ETriggerEvent::Completed, this, &AMovePawn::OnMove);
        }
        if (IA_Look)
        {
            EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AMovePawn::OnLook);
            EIC->BindAction(IA_Look, ETriggerEvent::Completed, this, &AMovePawn::OnLook);
        }
    }
}
void AMovePawn::OnMove(const FInputActionValue& Value)
{
    
    MoveInput = Value.Get<FVector2D>();
}

void AMovePawn::OnLook(const FInputActionValue& Value)
{
   
    LookInput = Value.Get<FVector2D>();
}

void AMovePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    ApplyRotation(DeltaTime);
    ApplyMovement(DeltaTime);
}

void AMovePawn::ApplyMovement(float DeltaTime)
{
    if (MoveInput.IsNearlyZero()) return;

    const FVector Forward = GetActorForwardVector();
    const FVector Right = GetActorRightVector();

    FVector MoveDir = (Forward * MoveInput.Y) + (Right * MoveInput.X);
    if (!MoveDir.IsNearlyZero())
    {
        MoveDir = MoveDir.GetSafeNormal();
        const FVector Delta = MoveDir * MoveSpeed * DeltaTime;

        FHitResult Hit;
        AddActorWorldOffset(Delta, true, &Hit);
    }
}

void AMovePawn::ApplyRotation(float DeltaTime)
{
   
    if (!FMath::IsNearlyZero(LookInput.X))
    {
        const float YawDelta = LookInput.X * YawSpeed * DeltaTime;
        AddActorLocalRotation(FRotator(0.f, YawDelta, 0.f));
    }

    
    if (!FMath::IsNearlyZero(LookInput.Y))
    {
        const float PitchDelta = -LookInput.Y * PitchSpeed * DeltaTime; 
        FRotator NewRot = SpringArm->GetRelativeRotation();
        NewRot.Pitch = FMath::ClampAngle(NewRot.Pitch + PitchDelta, PitchMin, PitchMax);
        NewRot.Roll = 0.f; 
        SpringArm->SetRelativeRotation(NewRot);
    }
}

