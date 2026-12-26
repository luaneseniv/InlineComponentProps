// Copyright (c) 2026 Luan Nguyen (luannguyentz@gmail.com)
// Distribited under the MIT License (MIT)

#include "IDetailCustomization.h"


class UActorComponent;

class FExtendedActorDetailsView : public IDetailCustomization
{
public:
    explicit FExtendedActorDetailsView(TSubclassOf<UActorComponent> InComponentBaseClass)
        : ComponentBaseClass(MoveTemp(InComponentBaseClass))
    {
    }

    static TSharedRef<IDetailCustomization> MakeInstance(TSubclassOf<UActorComponent> InComponentBaseClass)
    {
        return MakeShared<FExtendedActorDetailsView>(InComponentBaseClass);
    }

protected:
    void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder);

private:
    TSubclassOf<UActorComponent> ComponentBaseClass;
};