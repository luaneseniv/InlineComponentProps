// Copyright (c) 2026 Luan Nguyen (luannguyentz@gmail.com)
// Distribited under the MIT License (MIT)

#pragma once

#include "Engine/DeveloperSettings.h"

#include "InlineComponentPropsSettings.generated.h"

class AActor;
class UActorComponent;

UCLASS(Config=Plugin, DefaultConfig, meta=(AllowAbstract, DisplayName="Inline Component Properties"))
class UInlineComponentPropsSettings : public UDeveloperSettings
{
    GENERATED_BODY()

public:
    UInlineComponentPropsSettings(const FObjectInitializer& ObjectInitializers);

#if WITH_EDITOR
    void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

    static inline const UInlineComponentPropsSettings& Get()
    {
        const UInlineComponentPropsSettings* Settings =  GetDefault<UInlineComponentPropsSettings>();
        check(Settings);
        return *Settings;
    }

    const TSubclassOf<AActor>& GetAllowedActorClass() const { return AllowedActorClass; }
    const TSubclassOf<UActorComponent>& GetComponentBaseClass() const { return ComponentBaseClass; }

private:
    /**
     * Target Actor class to apply properties inlining.
     * Set to AActor to expose the component properties on all actors.
     */
    UPROPERTY(Config, EditAnywhere, Category="Inline Component Properties|Filters")
    TSubclassOf<AActor> AllowedActorClass = nullptr;

    /**
     * Show the properties of this component and it's subclasses in the Actor's details panel.
     */
    UPROPERTY(Config, EditAnywhere, Category="Inline Component Properties|Filters")
    TSubclassOf<UActorComponent> ComponentBaseClass = nullptr;

};