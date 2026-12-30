/*
    Author: Ryan Patrick
    Timestamp: 26-Jul-2025
    Purpose: Definitions of routines for constructing and controlling windows
 */

// IMGUI 3rd-party library includes
#include "imgui.h"
#include "imgui_internal.h"

// CppTrace 3rd-party library includes
#include <cpptrace/from_current.hpp>
#include <cpptrace/from_current_macros.hpp>

// Normal includes
#include "sym/data_types.hpp"
#include "sym/errors.hpp"
#include "sym/input_processing.hpp"
#include "sym/symmetric_group.hpp"
#include "symui/data_types.hpp"
#include "symui/error_presentation.hpp"
#include "symui/windows.hpp"

// C++ Standard library includes
#include <cinttypes>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <set>
#include <string>
#include <vector>

void SymUI::MainWindow()
{
    static bool showCalculator = false;
    static bool showOrder = false;
    static bool showSubgroups = false;
    static bool showAbout = false;

    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::MenuItem("Calculator"))
        {
            showCalculator = true;
        }
        if (ImGui::MenuItem("Order"))
        {
            showOrder = true;
        }
        if (ImGui::MenuItem("Subgroups"))
        {
            showSubgroups = true;
        }
        if (ImGui::MenuItem("About"))
        {
            showAbout = true;
        }

        ImGui::EndMainMenuBar();
    }

    if (showCalculator)
    {
        CPPTRACE_TRY
        {
            SymUI::CalculatorWindow(showCalculator);
        }
        CPPTRACE_CATCH(const std::exception & e)
        {
            std::string errorMsg = "Unhandled exception encountered in CalculatorWindow: ";
            Sym::PrintErrorToStdErrorStream(e, errorMsg);
            SymUI::ShowErrorPopup(e, errorMsg);
        }
    }

    if (showOrder)
    {
        CPPTRACE_TRY
        {
            SymUI::OrderWindow(showOrder);
        }
        CPPTRACE_CATCH(const std::exception & e)
        {
            std::string errorMsg = "Unhandled exception encountered in OrderWindow: ";
            Sym::PrintErrorToStdErrorStream(e, errorMsg);
            SymUI::ShowErrorPopup(e, errorMsg);
        }
    }
    
    if (showSubgroups)
    {
        CPPTRACE_TRY
        {
            SymUI::SubgroupsWindow(showSubgroups);
        }
        CPPTRACE_CATCH(const std::exception& e)
        {
            std::string errorMsg = "Unhandled exception encountered in SubgroupsWindow: ";
            Sym::PrintErrorToStdErrorStream(e, errorMsg);
            SymUI::ShowErrorPopup(e, errorMsg);
        }
    }

    if (showAbout)
    {
        SymUI::AboutWindow(showAbout);
    }
}

void SymUI::CalculatorWindow(bool& showWindow)
{
    static InputMode inputMode = CYCLE;
    static int n = 3;
    static int prevN = 3;
    static Sym::Permutation inputBuffer1 = Sym::InitializePermutation(n);
    static Sym::Permutation inputBuffer2 = Sym::InitializePermutation(n);
    static Sym::Permutation permutation1 = Sym::InitializePermutation(n);
    static Sym::Permutation permutation2 = Sym::InitializePermutation(n);
    static Sym::Permutation composition = Sym::InitializePermutation(n);
    static Sym::PermutationPtrVector permVector = { &inputBuffer1, &inputBuffer2, &permutation1, &permutation2, &composition };
    std::vector<ImVec2> perm2InputPositions;
    std::vector<ImVec2> perm1LabelPositions;
    static char rawCycleInput1[30] = "(1 2 3)";
    static char rawCycleInput2[30] = "(1 2 3)";
    static std::string compositionString;

    ImGui::Begin("Calculator", &showWindow, ImGuiWindowFlags_MenuBar);

    SymUI::SelectInputMode(inputMode);

    if (inputMode == TABLE)
    {
        static bool dataChanged = false;
        dataChanged = SymUI::PermutationSizeSlider(n, prevN, permVector);
        
        ImGui::Text("Left Permutation");
        if (ImGui::BeginTable("permutation1Table", n, ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_Borders))
        {
            for (int i = 0; i < n; i++)
            {
                char label[32];
                sprintf_s(label, "%d", i + 1);
                ImGui::TableNextColumn();
                ImGui::Text(label);
                ImRect cellRect = SymUI::GetTableCellRect();
                ImVec2 middleTop = ImVec2((cellRect.Max.x + cellRect.Min.x) / 2, cellRect.Min.y);
                perm1LabelPositions.push_back(middleTop);
            }

            for (int i = 0; i < n; i++)
            {
                ImGui::TableNextColumn();
                // '##hidden' tells imgui to not show the label. But it still needs a unique label to internally identify the input object
                std::string labelText = "##hidden Perm1Input " + std::to_string(i + 1);
                const char* label = labelText.c_str();
                // 0 step and 0 step_fast indicate "no plus or minus buttons".
                if (SymUI::InputUInt32(label, inputBuffer1[i], 0, 0))
                {
                    CPPTRACE_TRY
                    {
                        Sym::ProcessPermutationInput(i, inputBuffer1, permutation1);
                        dataChanged = true;
                    }
                    CPPTRACE_CATCH(const std::exception & e)
                    {
                        std::string errorMsg = "Exception encountered while processing permutation input: ";
                        Sym::PrintErrorToStdErrorStream(e, errorMsg);
                        SymUI::ShowErrorPopup(e, errorMsg);
                    }
                }
            }
        }

        ImGui::EndTable();

        ImGui::Spacing();
        ImGui::Spacing();
        ImGui::Spacing();
        ImGui::Spacing();
        
        ImGui::Text("Right Permutation");
        if (ImGui::BeginTable("permutation2Table", n, ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_Borders))
        {
            for (int i = 0; i < n; i++)
            {
                char label[32];
                sprintf_s(label, "%d", i + 1);
                ImGui::TableNextColumn();
                ImGui::Text(label);
            }

            ImGui::TableNextRow();

            for (int i = 0; i < n; i++)
            {
                ImGui::TableNextColumn();
                // '##hidden' tells imgui to not show the label. But it still needs a unique label to internally identify the input object
                std::string labelText = "##hidden Perm2Input " + std::to_string(i + 1);
                const char* label = labelText.c_str();
                // 0 step and 0 step_fast indicate "no plus or minus buttons".
                if (SymUI::InputUInt32(label, inputBuffer2[i], 0, 0))
                {
                    CPPTRACE_TRY
                    {
                        Sym::ProcessPermutationInput(i, inputBuffer2, permutation2);
                        dataChanged = true;
                    }
                    CPPTRACE_CATCH(const std::exception& e)
                    {
                        std::string errorMsg = "Exception encountered while processing permutation input: ";
                        Sym::PrintErrorToStdErrorStream(e, errorMsg);
                        SymUI::ShowErrorPopup(e, errorMsg);
                    }
                }

                ImRect cellRect = SymUI::GetTableCellRect();
                ImVec2 middleBottom = ImVec2((cellRect.Max.x + cellRect.Min.x) / 2, cellRect.Max.y);
                perm2InputPositions.push_back(middleBottom);
            }

            ImGui::EndTable();
        }

        //for (int i = 0; i < n; i++)
        //{
        //    int val = permutation2[i];
        //    SymUI::DrawArrowBetweenPoints(perm2InputPositions[i], perm1LabelPositions[val - 1], ImColor(255.0f, 0.0f, 0.0f));
        //}

        ImGui::Spacing();

        if (ImGui::Button("Commute"))
        {
            CPPTRACE_TRY
            {
                Sym::CommutePermutations(permutation1, permutation2);
                dataChanged = true;
            }
            CPPTRACE_CATCH(const std::exception & e)
            {
                std::string errorMsg = "Exception encountered while executing \"Commute\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);
            }
        }

        ImGui::SameLine(85);

        if (ImGui::Button("Use Output"))
        {
            CPPTRACE_TRY
            {
                // This transfers values to the internal data structure
                Sym::CopyPermutation(permutation1, composition);
                dataChanged = true;
            }
            CPPTRACE_CATCH(const std::exception & e)
            {
                std::string errorMsg = "Exception encountered while executing \"Use Output\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);
            }
        }

        ImGui::SameLine(180);

        if (ImGui::Button("Reset"))
        {
            CPPTRACE_TRY
            {
                for (Sym::Permutation* permutation : permVector)
                {
                    n = 3;
                    prevN = 3;
                    permutation->resize(3);
                    Sym::SetToIdentity(*permutation);
                }
                dataChanged = true;
            }
            CPPTRACE_CATCH(const std::exception & e)
            {
                std::string errorMsg = "Exception while executing \"Reset\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);
            }
        }

        if (ImGui::Button("Compose"))
        {
            CPPTRACE_TRY
            {
                composition = Sym::ComposePermutations(permutation1, permutation2);
            }
            CPPTRACE_CATCH(const std::exception& e)
            {
                std::string errorMsg = "Exception while executing \"Compose\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);
            }
        }

        if (dataChanged)
        {
            // This transfers values to the input fields so the change is visible to the user
            Sym::CopyPermutation(inputBuffer1, permutation1);
            Sym::CopyPermutation(inputBuffer2, permutation2);
            dataChanged = false;
        }

        ImGui::Spacing();
        ImGui::Spacing();

        ImGui::Text("Composition");
        if (ImGui::BeginTable("compositionTable", static_cast<int>(composition.size()), ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_Borders))
        {
            for (int i = 0; i < composition.size(); i++)
            {
                char label[32];
                sprintf_s(label, "%d", i + 1);
                ImGui::TableNextColumn();
                ImGui::Text(label);
            }

            ImGui::TableNextRow();

            for (int i = 0; i < composition.size(); i++)
            {
                char label[32];
                sprintf_s(label, "%d", composition[i]);
                ImGui::TableNextColumn();
                ImGui::Text(label);
            }
            ImGui::EndTable();
        }
    }
    else if (inputMode == CYCLE)
    {
        const float inputTextWidth = 200.0f;
        ImGui::SetNextItemWidth(inputTextWidth);
        ImGui::InputText("##hidden Permutation1 Cycle Input", rawCycleInput1, 30);

        const float spaceBetweenInputs = 40.0f;
        ImGui::SameLine(inputTextWidth + (spaceBetweenInputs / 2));

        ImGui::Text("∘");

        ImGui::SameLine(inputTextWidth + spaceBetweenInputs);

        ImGui::SetNextItemWidth(inputTextWidth);
        ImGui::InputText("##hidden Permutation2 Cycle Input", rawCycleInput2, 30);

        if (ImGui::Button("Use Output"))
        {
            CPPTRACE_TRY
            {
                // This transfers values to the internal data structure
                Sym::CopyPermutation(permutation1, composition);

                // This copies the cycle notation string into the user-visible input field
                std::string cycleStr = Sym::GetCycleNotationString(composition);
                strcpy(rawCycleInput1, cycleStr.c_str());
            }
            CPPTRACE_CATCH(const std::exception & e)
            {
                std::string errorMsg = "Exception encountered while executing \"Use Output\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);
            }
        }

        if (ImGui::Button("Compose"))
        {
            // Cleanup from previous runs
            compositionString = "";
            for (Sym::Permutation* perm : permVector)
            {
                Sym::SetToIdentity(*perm);
            }

            CPPTRACE_TRY
            {
                permutation1 = Sym::ProcessCycleNotationInput(rawCycleInput1);
                permutation2 = Sym::ProcessCycleNotationInput(rawCycleInput2);

                Sym::PermutationPtrVector permVec = { &permutation1, &permutation2 };
                Sym::ResizeAllToMax(permVec);

                composition = Sym::ComposePermutations(permutation1, permutation2);
                compositionString = Sym::GetCycleNotationString(composition);
            }
            CPPTRACE_CATCH(const std::exception& e)
            {
                std::string errorMsg = "Exception while executing \"Compose\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);

                compositionString = "";
                for (Sym::Permutation* perm : permVector)
                {
                    Sym::SetToIdentity(*perm);
                }
            }
        }

        ImGui::Spacing();
        ImGui::Spacing();

        ImGui::Text("Composition");
        ImGui::Text(compositionString.c_str());
    }

    ImGui::End();
}

void SymUI::OrderWindow(bool& showWindow)
{
    static InputMode inputMode = CYCLE;
    static int n = 3;
    static int prevN = 3;
    static Sym::Permutation inputBuffer = Sym::InitializePermutation(n);
    static Sym::Permutation permutation = Sym::InitializePermutation(n);
    static Sym::PermutationPtrVector permVector = { &inputBuffer, &permutation };
    static std::uint64_t order = 1;
    static char rawCycleInput1[30] = "(1 2 3)";
    static char rawCycleInput2[30] = "(1 2 3)";
    static std::string compositionString;

    ImGui::Begin("Order", &showWindow, ImGuiWindowFlags_MenuBar);

    SymUI::SelectInputMode(inputMode);

    if (inputMode == TABLE)
    {
        PermutationSizeSlider(n, prevN, permVector);

        if (ImGui::BeginTable("orderPermutationTable", n, ImGuiTableFlags_Resizable | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_Borders))
        {
            for (int i = 0; i < n; i++)
            {
                char label[32];
                sprintf_s(label, "%d", i + 1);
                ImGui::TableNextColumn();
                ImGui::Text(label);
            }

            ImGui::TableNextRow();

            for (int i = 0; i < n; i++)
            {
                ImGui::TableNextColumn();
                // '##hidden' tells imgui to not show the label. But it still needs a unique label to internally identify the input object
                std::string labelText = "##hidden OrderPermInput " + std::to_string(i + 1);
                const char* label = labelText.c_str();
                // 0 step and 0 step_fast indicate "no plus or minus buttons".
                if (SymUI::InputUInt32(label, inputBuffer[i], 0, 0))
                {
                    CPPTRACE_TRY
                    {
                        Sym::ProcessPermutationInput(i, inputBuffer, permutation);
                    }
                    CPPTRACE_CATCH(const std::exception & e)
                    {
                        std::string errorMsg = "Exception encountered while processing permutation input: ";
                        Sym::PrintErrorToStdErrorStream(e, errorMsg);
                        SymUI::ShowErrorPopup(e, errorMsg);
                    }
                }
            }
        }
        ImGui::EndTable();

        if (ImGui::Button("Calculate Order"))
        {
            CPPTRACE_TRY
            {
                order = Sym::CalculateOrder(permutation);
            }
            CPPTRACE_CATCH(const std::exception & e)
            {
                std::string errorMsg = "Exception while executing \"Calculate Order\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);
            }
        }
    }
    else if (inputMode == CYCLE)
    {
        ImGui::InputText("##hidden Permutation1 Cycle Input", rawCycleInput1, 30);

        if (ImGui::Button("Calculate Order"))
        {
            CPPTRACE_TRY
            {
                permutation = Sym::ProcessCycleNotationInput(rawCycleInput1);
                order = Sym::CalculateOrder(permutation);
            }
            CPPTRACE_CATCH(const std::exception & e)
            {
                std::string errorMsg = "Exception while executing \"Calculate Order\" command: ";
                Sym::PrintErrorToStdErrorStream(e, errorMsg);
                SymUI::ShowErrorPopup(e, errorMsg);

                for (Sym::Permutation* perm : permVector)
                {
                    Sym::SetToIdentity(*perm);
                }
            }
        }
    }

    ImGui::Text("Order: %" PRIu64, order);

    ImGui::End();
}

bool SymUI::PermutationSizeSlider(int& n, int& prevN, Sym::PermutationPtrVector& permVec)
{
    bool dataChanged = false;

    // The slider returns true if the value changed
    std::string label = "Symbols";
    if (ImGui::SliderInt(label.c_str(), &n, 1, 20))
    {
        dataChanged = true;

        if (prevN < n)
        {
            // Fill out the new cells at the end of the permutations with a default value
            for (int i = prevN; i < n; i++)
            {
                for (Sym::Permutation* permutation : permVec)
                {
                    permutation->push_back(i + 1);
                }
            }
        }

        if (prevN > n)
        {
            // If the permutation got smaller, there could be cells which contain values too large now.
            for (int i = 0; i < prevN - n; i++)
            {
                for (Sym::Permutation* permutation : permVec)
                {
                    Sym::ShrinkPermutationByOne(*permutation);
                }
            }
        }

        prevN = n;
    }

    return dataChanged;
}

void SymUI::DrawArrowBetweenPoints(ImVec2 source, ImVec2 dest, ImU32 color, float arrowSize, float lineThickness)
{
    ImDrawList* drawList = ImGui::GetForegroundDrawList();

    //ImVec2 direction = ImVec2(dest.x - source.x, dest.y - source.y);
    //float length = sqrtf(direction.x * direction.x + direction.y * direction.y); // Distance formula

    drawList->AddLine(source, dest, color, lineThickness);
}

ImRect SymUI::GetTableCellRect()
{
    ImGuiContext& g = *GImGui;
    ImGuiTable* table = g.CurrentTable;

    if (!table) {
        return ImRect(ImVec2(0, 0), ImVec2(0, 0));
    }

    int column = table->CurrentColumn;

    float x1 = table->Columns[column].MinX;
    float x2 = table->Columns[column].MaxX;

    float y1 = table->RowPosY1;
    float y2 = table->RowPosY2;

    return ImRect(ImVec2(x1, y1), ImVec2(x2, y2));
}

void SymUI::AboutWindow(bool& showWindow)
{
    ImGui::Begin("About", &showWindow);

    ImGui::Text("Symmetric Group Explorer Pre-Release Version");

    ImGui::Spacing();

    ImGui::Text("(c) 2024-2026 Ryan Patrick");

    ImGui::Spacing();

    ImGui::Text("License: GNU GPL Version 3");

    ImGui::End();
}

bool SymUI::InputUInt32(const char* label, std::uint32_t& v, int step, int step_fast, ImGuiInputTextFlags flags)
{
    int temp = static_cast<int>(v);
    bool returnVal = ImGui::InputInt(label, &temp, 0, 0);
    v = static_cast<std::uint32_t>(temp);
    return returnVal;
}

void SymUI::SelectInputMode(InputMode& inputMode)
{
    if (ImGui::BeginMenuBar())
    {
        if (ImGui::MenuItem("Table Notation"))
        {
            inputMode = TABLE;
        }
        if (ImGui::MenuItem("Cycle Notation"))
        {
            inputMode = CYCLE;
        }
        ImGui::EndMenuBar();
    }
}

void SymUI::SubgroupsWindow(bool& showWindow)
{
    static char rawGeneratorInput[30] = "(1 2 3)";
    static std::string generatedSubgroupStr;
    static std::string generatedSubgroupSizeStr;
    
    ImGui::Begin("Subgroups", &showWindow, ImGuiWindowFlags_MenuBar);

    ImGui::InputText("##hidden Generators Cycle Input", rawGeneratorInput, sizeof(rawGeneratorInput));

    if (ImGui::Button("Find Generated Subgroup"))
    {
        CPPTRACE_TRY
        {
            std::vector<std::string> cycleNotationStrings;
            Sym::SplitCommaSeperatedString(rawGeneratorInput, cycleNotationStrings);
            Sym::PermutationSet permutations;
            for (std::size_t i = 0; i < cycleNotationStrings.size(); ++i)
            {
                const Sym::Permutation perm = Sym::ProcessCycleNotationInput(cycleNotationStrings.at(i).c_str());
                permutations.insert(perm);
            }

            Sym::ResizeAllToMax(permutations);
            Sym::PermutationSet subgroup = Sym::FindGeneratedSubgroup(permutations);

            generatedSubgroupStr = "{ ";
            std::size_t iteration = 1;
            for (const Sym::Permutation& element : subgroup)
            {
                std::string cycleStr = Sym::GetCycleNotationString(element);
                generatedSubgroupStr += cycleStr;
                generatedSubgroupStr += iteration == subgroup.size() ? "" : ", ";
                iteration++;
            }
            generatedSubgroupStr += " }";
            generatedSubgroupSizeStr = std::to_string(subgroup.size());
        }
        CPPTRACE_CATCH(const std::exception& e)
        {
            std::string errorMsg = "Exception while executing \"Calculate Generated Subgroup\" command: ";
            Sym::PrintErrorToStdErrorStream(e, errorMsg);
            SymUI::ShowErrorPopup(e, errorMsg);
        }
    }

    ImGui::Spacing();
    ImGui::Spacing();

    ImGui::Text("Generated Subgroup");

    // Use ImGui::InputText so that the output is selectable. But make it read-only.
    // Make it look like ordinary "Imgui::Text" with no input field background, border, and padding
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputText("##GeneratedSubgroup", generatedSubgroupStr.data(),
                     generatedSubgroupStr.size() + 1, ImGuiInputTextFlags_ReadOnly);
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor();
    ImGui::Text("Order");
    ImGui::Text(generatedSubgroupSizeStr.c_str());

    ImGui::End();
}
