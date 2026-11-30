/**************************************************************************
 * Copyright 2024 UdeM - GRIS - Gaël LANE LÉPINE                         *
 *                                                                        *
 * This file is part of ControlGris, a multi-source spatialization plugin *
 *                                                                        *
 * ControlGris is free software: you can redistribute it and/or modify    *
 * it under the terms of the GNU Lesser General Public License as         *
 * published by the Free Software Foundation, either version 3 of the     *
 * License, or (at your option) any later version.                        *
 *                                                                        *
 * ControlGris is distributed in the hope that it will be useful,         *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of         *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the          *
 * GNU Lesser General Public License for more details.                    *
 *                                                                        *
 * You should have received a copy of the GNU Lesser General Public       *
 * License along with ControlGris.  If not, see                           *
 * <https://www.gnu.org/licenses/>.                                       *
 *************************************************************************/

#pragma once

#include <JuceHeader.h>

namespace gris
{
class GrisLookAndFeel;
//==============================================================================
class NumSlider
    : public juce::Slider
    , private juce::TextEditor::Listener
{
public:
    //==============================================================================
    enum class popupMenuItems { copy = 100, paste };
    //==============================================================================
    NumSlider(GrisLookAndFeel & grisLookAndFeel);
    ~NumSlider() override;

    void mouseWheelMove(const juce::MouseEvent & event, const juce::MouseWheelDetails & wheel) override;
    void paint(juce::Graphics & g) override;
    void valueChanged() override;
    void mouseDown(const juce::MouseEvent & event) override;
    void mouseDrag(const juce::MouseEvent & event) override;
    void mouseUp(const juce::MouseEvent & event) override;
    void mouseDoubleClick(const juce::MouseEvent & event) override;

    void setDefaultNumDecimalPlacesToDisplay(int numDec);
    void setDefaultReturnValue(double value);
    void setWrapAround(bool shouldWrap) { mWrapAround = shouldWrap; }

private:
    //==============================================================================
    void textEditorReturnKeyPressed(juce::TextEditor & ed) override;
    void textEditorEscapeKeyPressed(juce::TextEditor & ed) override;

    //==============================================================================
    void setTextFromPopupTextEditor(juce::String newText);
    [[nodiscard]] double limitValue(double value) const;

    void startFineClickDragging(const juce::MouseEvent & event);
    void stopFineClickDragging(const juce::MouseEvent & event);

    GrisLookAndFeel & mGrisLookAndFeel;
    juce::PopupMenu mTextEditorPopupMenu;
    juce::PopupMenu mCopyPasteMenu;

    //==============================================================================
    juce::Time mLastTime{ 0 };
    double mLastValue{ 0 };
    int mDefaultNumDecimalToDisplay{ 1 };
    double mDefaultReturnValue{};
    juce::Point<int> mMouseDragStartPos;
    juce::Point<float> mMouseScreenPos;
    bool mIsFineDragging{};
    int mMouseDiffFromStartY{};
    double mIncrementBuffer{};
    bool mWrapAround{};

    //==============================================================================
    JUCE_LEAK_DETECTOR(NumSlider)
};
} // namespace gris
