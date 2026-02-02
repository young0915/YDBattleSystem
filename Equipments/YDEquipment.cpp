// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipments/YDEquipment.h"

#include "GameFramework/Character.h"

// Sets default values
AYDEquipment::AYDEquipment()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EquipmentMesh"));
	SetRootComponent(Mesh);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AYDEquipment::BeginPlay()
{
	Super::BeginPlay();
}

void AYDEquipment::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AYDEquipment::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (UStaticMeshComponent* StaticMesh = Cast<UStaticMeshComponent>(Mesh))
	{
		StaticMesh->SetStaticMesh(MeshAsset);
	}
}

void AYDEquipment::EquipItem(bool IsLeftWeapon)
{
}

void AYDEquipment::UnEquipItem()
{
}

void AYDEquipment::AttachToOwner(FName SocketName)
{
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		if (USkeletalMeshComponent* CharacterMesh = OwnerCharacter->GetMesh())
		{
			AttachToComponent(CharacterMesh, FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), SocketName);
		}
	}
}
