#include "InlineComponentPropsSettings.h"
#include "GameFramework/Actor.h"
#include "Components/ActorComponent.h"
#include "InlineComponentPropsModule.h"

UInlineComponentPropsSettings::UInlineComponentPropsSettings(const FObjectInitializer& ObjectInitializers)
    : Super(ObjectInitializers)
{
    CategoryName = "Plugins";
    SectionName = "InlineComponentProperties";

    AllowedActorClass = AActor::StaticClass();
    ComponentBaseClass = UActorComponent::StaticClass();
}

void UInlineComponentPropsSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    const FName ChangedPropName = PropertyChangedEvent.GetPropertyName();

    if (ChangedPropName == NAME_None
        || (ChangedPropName != GET_MEMBER_NAME_CHECKED(UInlineComponentPropsSettings, AllowedActorClass)
            && ChangedPropName != GET_MEMBER_NAME_CHECKED(UInlineComponentPropsSettings, ComponentBaseClass)))
    {
        return;
    }

    FInlineComponentPropsModule& InlineCompPropsModule = FInlineComponentPropsModule::Get();
    InlineCompPropsModule.UnregisterCustomDetailsPanel();
    InlineCompPropsModule.RegisterCustomDetailsPanel();

    Super::PostEditChangeProperty(PropertyChangedEvent);
}
