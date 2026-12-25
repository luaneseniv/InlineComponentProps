#include "ExtendedActorDetailsView.h"
#include "DetailLayoutBuilder.h"
#include "DetailCategoryBuilder.h"


void FExtendedActorDetailsView::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
    TArray<TWeakObjectPtr<AActor>> SelectedActors =  DetailBuilder.GetObjectsOfTypeBeingCustomized<AActor>();
    if (SelectedActors.IsEmpty() || !ComponentBaseClass)
    {
        return;
    }

    TMap<UClass*, TArray<UObject*>> ComponentsByClassMap;

    // find and classify components by class
    for (const TWeakObjectPtr<AActor>& WeakActor : SelectedActors)
    {
        if (!WeakActor.IsValid())
        {
            continue;
        }

        TInlineComponentArray<UActorComponent*> ActorComponents;
        WeakActor.Pin()->GetComponents(ComponentBaseClass, ActorComponents);

        for (UActorComponent* Component :  ActorComponents)
        {
            ComponentsByClassMap.FindOrAdd(Component->GetClass()).Add(Component);
        }
        
    }

    if (ComponentsByClassMap.IsEmpty())
    {
        return;
    }

    // Create new category for each component class
    for (const auto& [Class, Components] : ComponentsByClassMap)
    {
        const FName CategoryName = Class->GetFName();

        // Add custom category
        IDetailCategoryBuilder& CategoryBuilder = DetailBuilder.EditCategory(
            CategoryName,
            Class->GetDisplayNameText(),
            ECategoryPriority::Important);

        FAddPropertyParams PropParams;
        {
            PropParams.ForceShowProperty();
            PropParams.HideRootObjectNode(true);
            PropParams.UniqueId(CategoryName);
        }
        
        CategoryBuilder.AddExternalObjects(Components, EPropertyLocation::Common, PropParams);
    }
}
