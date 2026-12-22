#include "Dialogs.h"

void askForText(const juce::String& title,
                const std::vector<TextField>& fields,
                std::function<void(const juce::StringArray&)> onAccept)
{
    auto* window = new juce::AlertWindow(title, {}, juce::MessageBoxIconType::NoIcon);

    for (const auto& field : fields)
        window->addTextEditor(field.label, field.value, field.label);

    window->getTextEditor(fields.front().label)->setExplicitFocusOrder(1);

    window->addButton("Save", 1, juce::KeyPress(juce::KeyPress::returnKey));
    window->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

    const auto onClose = [window, fields, onAccept](int result)
    {
        if (result != 1)
            return;

        juce::StringArray values;

        for (const auto& field : fields)
            values.add(window->getTextEditorContents(field.label));

        onAccept(values);
    };

    window->enterModalState(true, juce::ModalCallbackFunction::create(onClose), true);
}

void askForConfirmation(const juce::String& title,
                        const juce::String& message,
                        std::function<void()> onAccept)
{
    auto* window = new juce::AlertWindow(title, message, juce::MessageBoxIconType::WarningIcon);

    window->addButton("Delete", 1);
    window->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

    const auto onClose = [onAccept](int result)
    {
        if (result == 1)
            onAccept();
    };

    window->enterModalState(true, juce::ModalCallbackFunction::create(onClose), true);
}
