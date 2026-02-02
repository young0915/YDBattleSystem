// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "YDEquipment.generated.h"

UCLASS()
class YD_API AYDEquipment : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Equipment | Mesh")
	UStaticMesh* MeshAsset;

	UPROPERTY(EditAnywhere, Category = "Equipment | Mesh")
	UMeshComponent* Mesh;
	
public:	
	AYDEquipment();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
virtual void OnConstruction(const FTransform& Transform) override;

public:
	virtual void EquipItem(bool IsLeftWeapon= false);

	virtual void UnEquipItem();

	virtual void AttachToOwner(FName SocketName);
};
