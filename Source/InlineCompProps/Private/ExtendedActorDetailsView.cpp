#include "ExtendedActorDetailsView.h"
#include "DetailLayoutBuilder.h"
#include "InlineComponentPropsUtilities.h"

void FExtendedActorDetailsView::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
    const TArray<TWeakObjectPtr<AActor>>& SelectedActors =  DetailBuilder.GetObjectsOfTypeBeingCustomized<AActor>();
    if (SelectedActors.IsEmpty() || !ComponentBaseClass)
    {
        return;
    }

    InlineCompPropsUtilities::ExtendedActorDetailsView(DetailBuilder, ComponentBaseClass, SelectedActors);
}
