#pragma once

#include "Library.h"

class LibraryStore
{
public:
    explicit LibraryStore(const juce::File& fileToUse);

    bool save(const Library& library) const;
    Library load() const;

    static juce::File getDefaultFile();

private:
    juce::File file;
};
