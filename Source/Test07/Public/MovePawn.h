
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "MovePawn.generated.h"

class UCapsuleComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;

class UInputAction;
class UInputMappingContext;

UCLASS()
class TEST07_API AMovePawn : public APawn
{
    GENERATED_BODY()

public:
    AMovePawn();

    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
    virtual void BeginPlay() override;

protected:
    
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UCapsuleComponent* Capsule;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* Mesh;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    USpringArmComponent* SpringArm;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UCameraComponent* Camera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
    UInputAction* IA_Move;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
    UInputAction* IA_Look;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
    UInputMappingContext* IMC_Default;
    
    UPROPERTY(EditAnywhere, Category = "Movement")
    float MoveSpeed = 450.0f; 

    UPROPERTY(EditAnywhere, Category = "Movement")
    float YawSpeed = 120.0f;  

    UPROPERTY(EditAnywhere, Category = "Movement")
    float PitchSpeed = 90.0f; 

   
    UPROPERTY(EditAnywhere, Category = "Movement")
    float PitchMin = -80.0f;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float PitchMax = 40.0f;

    

private:
    
    FVector2D MoveInput; // X=Right, Y=Forward
    FVector2D LookInput; // X=Yaw,   Y=Pitch

    
    void OnMove(const FInputActionValue& Value);
    void OnLook(const FInputActionValue& Value);

    
    void ApplyMovement(float DeltaTime);
    void ApplyRotation(float DeltaTime);

};
