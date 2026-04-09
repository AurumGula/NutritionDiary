#ifndef STATISTICSFORM_H
#define STATISTICSFORM_H

#pragma once

#include "Data.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Printing;
using namespace System::Windows::Forms::DataVisualization::Charting;

namespace Zoje {

    public ref class NewProgressBar : public System::Windows::Forms::ProgressBar
    {
    public:
        NewProgressBar()
        {
            this->SetStyle(ControlStyles::UserPaint, true);
            this->SetStyle(ControlStyles::AllPaintingInWmPaint, true);
            this->SetStyle(ControlStyles::DoubleBuffer, true);
            this->Height = 28;
        }

    protected:
        virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override
        {
            System::Drawing::Rectangle rect = System::Drawing::Rectangle(0, 0, this->Width, this->Height);
            System::Drawing::Graphics^ g = e->Graphics;
            g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

            System::Drawing::Drawing2D::GraphicsPath^ backPath = GetRoundedRect(rect, 8);
            g->FillPath(gcnew System::Drawing::SolidBrush(System::Drawing::Color::FromArgb(240, 240, 240)), backPath);
            delete backPath;

            if (this->Value > 0)
            {
                int fillWidth = (int)((this->Value * this->Width) / (float)this->Maximum);
                System::Drawing::Rectangle fillRect = System::Drawing::Rectangle(0, 0, fillWidth, this->Height);
                System::Drawing::Drawing2D::GraphicsPath^ fillPath = GetRoundedRect(fillRect, 8);

                System::Drawing::Color startColor = this->ForeColor;
                System::Drawing::Color endColor = System::Drawing::Color::FromArgb(
                    System::Math::Min(255, startColor.R + 40),
                    System::Math::Min(255, startColor.G + 40),
                    System::Math::Min(255, startColor.B + 40));

                System::Drawing::Drawing2D::LinearGradientBrush^ brush = gcnew System::Drawing::Drawing2D::LinearGradientBrush(fillRect, startColor, endColor, System::Drawing::Drawing2D::LinearGradientMode::Horizontal);
                g->FillPath(brush, fillPath);
                delete brush;
                delete fillPath;
            }
        }

    private:
        System::Drawing::Drawing2D::GraphicsPath^ GetRoundedRect(System::Drawing::Rectangle rect, int radius)
        {
            System::Drawing::Drawing2D::GraphicsPath^ path = gcnew System::Drawing::Drawing2D::GraphicsPath();
            path->AddArc(rect.X, rect.Y, radius, radius, 180, 90);
            path->AddArc(rect.X + rect.Width - radius, rect.Y, radius, radius, 270, 90);
            path->AddArc(rect.X + rect.Width - radius, rect.Y + rect.Height - radius, radius, radius, 0, 90);
            path->AddArc(rect.X, rect.Y + rect.Height - radius, radius, radius, 90, 90);
            path->CloseFigure();
            return path;
        }
    };

    public ref class StatisticsForm : public System::Windows::Forms::Form
    {
    public:
        StatisticsForm(void)
        {
            components = gcnew System::ComponentModel::Container();
            CreateComponents();
            InitializeForm();
            LoadUserSettings();
            LoadStatistics(System::DateTime::Today.AddDays(-30), System::DateTime::Today);
        }

    protected:
        ~StatisticsForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        int targetCalories;
        double targetProteins;
        double targetFats;
        double targetCarbs;

        System::Collections::Generic::Dictionary<System::DateTime, TotalFoodNutrients^>^ dailyStats;
        System::Collections::Generic::Dictionary<System::String^, double>^ productStats;
        array<double>^ mealStats;
        int daysCount;
        System::DateTime currentStartDate;
        System::DateTime currentEndDate;

        System::Windows::Forms::TableLayoutPanel^ mainTableLayout;
        System::Windows::Forms::Panel^ topPanel;
        System::Windows::Forms::Panel^ contentPanel;

        System::Windows::Forms::FlowLayoutPanel^ topFlowPanel;
        System::Windows::Forms::Label^ lblPeriod;
        System::Windows::Forms::ComboBox^ cmbPeriod;
        System::Windows::Forms::Label^ lblFrom;
        System::Windows::Forms::DateTimePicker^ dtpStartDate;
        System::Windows::Forms::Label^ lblTo;
        System::Windows::Forms::DateTimePicker^ dtpEndDate;
        System::Windows::Forms::Button^ btnRefresh;
        System::Windows::Forms::Button^ btnExportPDF;
        System::Windows::Forms::Button^ btnSettings;

        System::Windows::Forms::GroupBox^ grpNutrientsChart;
        System::Windows::Forms::DataVisualization::Charting::Chart^ chartNutrients;

        System::Windows::Forms::GroupBox^ grpKeyMetrics;
        System::Windows::Forms::TableLayoutPanel^ metricsLayout;
        System::Windows::Forms::Label^ lblCaloriesValue;
        NewProgressBar^ progressBarCalories;
        System::Windows::Forms::Label^ lblCaloriesPercent;
        System::Windows::Forms::Label^ lblProteinsValue;
        NewProgressBar^ progressBarProteins;
        System::Windows::Forms::Label^ lblProteinsPercent;
        System::Windows::Forms::Label^ lblFatsValue;
        NewProgressBar^ progressBarFats;
        System::Windows::Forms::Label^ lblFatsPercent;
        System::Windows::Forms::Label^ lblCarbsValue;
        NewProgressBar^ progressBarCarbs;
        System::Windows::Forms::Label^ lblCarbsPercent;

        System::Windows::Forms::GroupBox^ grpDynamicsChart;
        System::Windows::Forms::DataVisualization::Charting::Chart^ chartDynamics;

        System::Windows::Forms::GroupBox^ grpTopProducts;
        System::Windows::Forms::DataGridView^ dgvTopProducts;

        System::Windows::Forms::GroupBox^ grpMealDistribution;
        System::Windows::Forms::TableLayoutPanel^ mealLayout;
        array<System::Windows::Forms::Label^>^ mealLabels;
        array<NewProgressBar^>^ mealBars;
        array<System::Windows::Forms::Label^>^ mealValues;
        array<System::Windows::Forms::Label^>^ mealPercents;

        System::Windows::Forms::Form^ settingsForm;
        System::Windows::Forms::NumericUpDown^ settingsNumCalories;
        System::Windows::Forms::NumericUpDown^ settingsNumProteins;
        System::Windows::Forms::NumericUpDown^ settingsNumFats;
        System::Windows::Forms::NumericUpDown^ settingsNumCarbs;

        System::Drawing::Printing::PrintDocument^ printDocument;
        System::Windows::Forms::PrintPreviewDialog^ printPreviewDialog;

        System::ComponentModel::BackgroundWorker^ backgroundWorker;

        array<System::Drawing::Color>^ mealColors;

    private:
        void CreateComponents()
        {
            mainTableLayout = gcnew System::Windows::Forms::TableLayoutPanel();
            topPanel = gcnew System::Windows::Forms::Panel();
            contentPanel = gcnew System::Windows::Forms::Panel();

            topFlowPanel = gcnew System::Windows::Forms::FlowLayoutPanel();
            lblPeriod = gcnew System::Windows::Forms::Label();
            cmbPeriod = gcnew System::Windows::Forms::ComboBox();
            lblFrom = gcnew System::Windows::Forms::Label();
            dtpStartDate = gcnew System::Windows::Forms::DateTimePicker();
            lblTo = gcnew System::Windows::Forms::Label();
            dtpEndDate = gcnew System::Windows::Forms::DateTimePicker();
            btnRefresh = gcnew System::Windows::Forms::Button();
            btnExportPDF = gcnew System::Windows::Forms::Button();
            btnSettings = gcnew System::Windows::Forms::Button();

            grpNutrientsChart = gcnew System::Windows::Forms::GroupBox();
            chartNutrients = gcnew System::Windows::Forms::DataVisualization::Charting::Chart();

            grpKeyMetrics = gcnew System::Windows::Forms::GroupBox();
            metricsLayout = gcnew System::Windows::Forms::TableLayoutPanel();

            grpDynamicsChart = gcnew System::Windows::Forms::GroupBox();
            chartDynamics = gcnew System::Windows::Forms::DataVisualization::Charting::Chart();

            grpTopProducts = gcnew System::Windows::Forms::GroupBox();
            dgvTopProducts = gcnew System::Windows::Forms::DataGridView();

            grpMealDistribution = gcnew System::Windows::Forms::GroupBox();
            mealLayout = gcnew System::Windows::Forms::TableLayoutPanel();

            lblCaloriesValue = gcnew System::Windows::Forms::Label();
            progressBarCalories = gcnew NewProgressBar();
            lblCaloriesPercent = gcnew System::Windows::Forms::Label();
            lblProteinsValue = gcnew System::Windows::Forms::Label();
            progressBarProteins = gcnew NewProgressBar();
            lblProteinsPercent = gcnew System::Windows::Forms::Label();
            lblFatsValue = gcnew System::Windows::Forms::Label();
            progressBarFats = gcnew NewProgressBar();
            lblFatsPercent = gcnew System::Windows::Forms::Label();
            lblCarbsValue = gcnew System::Windows::Forms::Label();
            progressBarCarbs = gcnew NewProgressBar();
            lblCarbsPercent = gcnew System::Windows::Forms::Label();

            mealLabels = gcnew array<System::Windows::Forms::Label^>(3);
            mealBars = gcnew array<NewProgressBar^>(3);
            mealValues = gcnew array<System::Windows::Forms::Label^>(3);
            mealPercents = gcnew array<System::Windows::Forms::Label^>(3);

            for (int i = 0; i < 3; i++)
            {
                mealLabels[i] = gcnew System::Windows::Forms::Label();
                mealBars[i] = gcnew NewProgressBar();
                mealValues[i] = gcnew System::Windows::Forms::Label();
                mealPercents[i] = gcnew System::Windows::Forms::Label();
            }

            backgroundWorker = gcnew System::ComponentModel::BackgroundWorker();
            backgroundWorker->WorkerReportsProgress = false;
            backgroundWorker->WorkerSupportsCancellation = false;

            printDocument = gcnew System::Drawing::Printing::PrintDocument();
            printPreviewDialog = gcnew System::Windows::Forms::PrintPreviewDialog();

            mealColors = gcnew array<System::Drawing::Color>(3);
            mealColors[0] = System::Drawing::Color::FromArgb(52, 152, 219);
            mealColors[1] = System::Drawing::Color::FromArgb(46, 204, 113);
            mealColors[2] = System::Drawing::Color::FromArgb(155, 89, 182);
        }

        void InitializeForm()
        {
            this->SuspendLayout();

            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(1113, 591);
            this->Text = L"Статистика питания";
            this->BackColor = System::Drawing::Color::FromArgb(203, 158, 151);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->AutoScroll = true;

            SetupTopPanel();
            SetupContentPanel();
            SetupCharts();
            SetupEventHandlers();

            mainTableLayout->Dock = System::Windows::Forms::DockStyle::Fill;
            mainTableLayout->RowCount = 2;
            mainTableLayout->ColumnCount = 1;
            mainTableLayout->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 65));
            mainTableLayout->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Percent, 100));

            mainTableLayout->Controls->Add(topPanel, 0, 0);
            mainTableLayout->Controls->Add(contentPanel, 0, 1);

            this->Controls->Add(mainTableLayout);

            this->ResumeLayout(false);
        }

        void SetupTopPanel()
        {
            topPanel->Dock = System::Windows::Forms::DockStyle::Fill;
            topPanel->BackColor = System::Drawing::Color::FromArgb(106, 43, 61);
            topPanel->Padding = System::Windows::Forms::Padding(12, 8, 12, 8);

            topFlowPanel->Dock = System::Windows::Forms::DockStyle::Fill;
            topFlowPanel->FlowDirection = System::Windows::Forms::FlowDirection::LeftToRight;
            topFlowPanel->WrapContents = false;
            topFlowPanel->AutoSize = false;

            lblPeriod->Text = L"Период:";
            lblPeriod->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold);
            lblPeriod->ForeColor = System::Drawing::Color::White;
            lblPeriod->AutoSize = true;
            lblPeriod->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);

            cmbPeriod->Size = System::Drawing::Size(105, 40);
            cmbPeriod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            cmbPeriod->BackColor = System::Drawing::Color::White;
            cmbPeriod->Font = gcnew System::Drawing::Font(L"Segoe UI", 16);
            cmbPeriod->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            cmbPeriod->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);
            cmbPeriod->Items->Add(L"День");
            cmbPeriod->Items->Add(L"Неделя");
            cmbPeriod->Items->Add(L"Месяц");
            cmbPeriod->Items->Add(L"Произвольный");
            cmbPeriod->SelectedIndex = 2;

            lblFrom->Text = L"с";
            lblFrom->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold);
            lblFrom->ForeColor = System::Drawing::Color::White;
            lblFrom->AutoSize = true;
            lblFrom->Margin = System::Windows::Forms::Padding(0, 0, 8, 0);

            dtpStartDate->Size = System::Drawing::Size(137, 40);
            dtpStartDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
            dtpStartDate->Font = gcnew System::Drawing::Font(L"Segoe UI", 19);
            dtpStartDate->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);
            dtpStartDate->CalendarMonthBackground = System::Drawing::Color::White;
            dtpStartDate->CalendarForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            dtpStartDate->Value = System::DateTime::Today.AddDays(-30);
            dtpStartDate->Enabled = false;

            lblTo->Text = L"по";
            lblTo->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold);
            lblTo->ForeColor = System::Drawing::Color::White;
            lblTo->AutoSize = true;
            lblTo->Margin = System::Windows::Forms::Padding(0, 0, 8, 0);

            dtpEndDate->Size = System::Drawing::Size(137, 40);
            dtpEndDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
            dtpEndDate->Font = gcnew System::Drawing::Font(L"Segoe UI", 19);
            dtpEndDate->Margin = System::Windows::Forms::Padding(0, 0, 20, 0);
            dtpEndDate->CalendarMonthBackground = System::Drawing::Color::White;
            dtpEndDate->CalendarForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            dtpEndDate->Value = System::DateTime::Today;
            dtpEndDate->Enabled = false;

            btnRefresh->Text = L"Обновить";
            btnRefresh->Size = System::Drawing::Size(140, 40);
            btnRefresh->BackColor = System::Drawing::Color::FromArgb(52, 152, 219);
            btnRefresh->ForeColor = System::Drawing::Color::White;
            btnRefresh->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnRefresh->FlatAppearance->BorderSize = 0;
            btnRefresh->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold);
            btnRefresh->Cursor = System::Windows::Forms::Cursors::Hand;
            btnRefresh->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);
            btnRefresh->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            btnRefresh->UseVisualStyleBackColor = false;

            btnExportPDF->Text = L"Экспорт";
            btnExportPDF->Size = System::Drawing::Size(140, 40);
            btnExportPDF->BackColor = System::Drawing::Color::FromArgb(46, 204, 113);
            btnExportPDF->ForeColor = System::Drawing::Color::White;
            btnExportPDF->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnExportPDF->FlatAppearance->BorderSize = 0;
            btnExportPDF->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold);
            btnExportPDF->Cursor = System::Windows::Forms::Cursors::Hand;
            btnExportPDF->Margin = System::Windows::Forms::Padding(0, 0, 12, 0);
            btnExportPDF->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            btnExportPDF->UseVisualStyleBackColor = false;

            btnSettings->Text = L"Настройки";
            btnSettings->Size = System::Drawing::Size(140, 40);
            btnSettings->BackColor = System::Drawing::Color::FromArgb(149, 165, 166);
            btnSettings->ForeColor = System::Drawing::Color::White;
            btnSettings->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnSettings->FlatAppearance->BorderSize = 0;
            btnSettings->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold);
            btnSettings->Cursor = System::Windows::Forms::Cursors::Hand;
            btnSettings->Margin = System::Windows::Forms::Padding(0, 0, 0, 0);
            btnSettings->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            btnSettings->UseVisualStyleBackColor = false;

            topFlowPanel->Controls->Add(lblPeriod);
            topFlowPanel->Controls->Add(cmbPeriod);
            topFlowPanel->Controls->Add(lblFrom);
            topFlowPanel->Controls->Add(dtpStartDate);
            topFlowPanel->Controls->Add(lblTo);
            topFlowPanel->Controls->Add(dtpEndDate);
            topFlowPanel->Controls->Add(btnRefresh);
            topFlowPanel->Controls->Add(btnExportPDF);
            topFlowPanel->Controls->Add(btnSettings);

            topPanel->Controls->Add(topFlowPanel);
        }
        void SetupContentPanel()
        {
            contentPanel->Dock = System::Windows::Forms::DockStyle::Fill;
            contentPanel->AutoScroll = true;
            contentPanel->BackColor = System::Drawing::Color::FromArgb(203, 158, 151);
            contentPanel->Padding = System::Windows::Forms::Padding(15);

            System::Windows::Forms::TableLayoutPanel^ innerLayout = gcnew System::Windows::Forms::TableLayoutPanel();
            innerLayout->Dock = System::Windows::Forms::DockStyle::Top;
            innerLayout->AutoSize = true;
            innerLayout->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
            innerLayout->Padding = System::Windows::Forms::Padding(10);
            innerLayout->ColumnCount = 2;
            innerLayout->RowCount = 3;
            innerLayout->CellBorderStyle = System::Windows::Forms::TableLayoutPanelCellBorderStyle::None;
            innerLayout->BackColor = System::Drawing::Color::FromArgb(203, 158, 151);

            innerLayout->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 470));
            innerLayout->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 420));
            innerLayout->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 280));

            innerLayout->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 45));
            innerLayout->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 55));

            SetupNutrientsPanel();
            SetupMetricsPanel();

            grpNutrientsChart->Height = 440;
            grpKeyMetrics->Height = 440;

            innerLayout->Controls->Add(grpNutrientsChart, 0, 0);
            innerLayout->Controls->Add(grpKeyMetrics, 1, 0);

            SetupDynamicsPanel();
            SetupTopProductsPanel();
            innerLayout->Controls->Add(grpDynamicsChart, 0, 1);
            innerLayout->Controls->Add(grpTopProducts, 1, 1);

            SetupMealDistributionPanel();
            innerLayout->SetColumnSpan(grpMealDistribution, 2);
            innerLayout->Controls->Add(grpMealDistribution, 0, 2);

            contentPanel->Controls->Add(innerLayout);
        }
        void SetupNutrientsPanel()
        {
            grpNutrientsChart->Text = L" Соотношение БЖУ (калории)";
            grpNutrientsChart->Dock = System::Windows::Forms::DockStyle::Fill;
            grpNutrientsChart->Padding = System::Windows::Forms::Padding(15);
            grpNutrientsChart->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold);
            grpNutrientsChart->BackColor = System::Drawing::Color::White;
            grpNutrientsChart->ForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            grpNutrientsChart->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            grpNutrientsChart->Margin = System::Windows::Forms::Padding(5, 5, 5, 5);

            chartNutrients->Dock = System::Windows::Forms::DockStyle::Fill;
            chartNutrients->BackColor = System::Drawing::Color::White;

            System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea = gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea();
            chartArea->BackColor = System::Drawing::Color::White;
            chartArea->Position->Auto = true;
            chartArea->InnerPlotPosition->Auto = true;
            chartNutrients->ChartAreas->Add(chartArea);

            System::Windows::Forms::DataVisualization::Charting::Legend^ legend = gcnew System::Windows::Forms::DataVisualization::Charting::Legend();
            legend->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Bottom;
            legend->Alignment = System::Drawing::StringAlignment::Center;
            legend->BackColor = System::Drawing::Color::White;
            legend->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            chartNutrients->Legends->Add(legend);

            grpNutrientsChart->Controls->Add(chartNutrients);
        }
        void SetupMetricsPanel()
        {
            grpKeyMetrics->Text = L" Средние показатели за период";
            grpKeyMetrics->Dock = System::Windows::Forms::DockStyle::Fill;
            grpKeyMetrics->Padding = System::Windows::Forms::Padding(15);
            grpKeyMetrics->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold);
            grpKeyMetrics->BackColor = System::Drawing::Color::White;
            grpKeyMetrics->ForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            grpKeyMetrics->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            grpKeyMetrics->Margin = System::Windows::Forms::Padding(5, 5, 5, 5);
            grpKeyMetrics->AutoSize = false;
            grpKeyMetrics->Height = 420;

            grpKeyMetrics->Controls->Clear();

            System::Windows::Forms::Panel^ contentPanel = gcnew System::Windows::Forms::Panel();
            contentPanel->Dock = System::Windows::Forms::DockStyle::Fill;
            contentPanel->AutoScroll = false;
            contentPanel->BackColor = System::Drawing::Color::White;

            int startY = 20;
            int rowHeight = 85;
            int labelWidth = 140;
            int valueWidth = 120;
            int barWidth = 180;
            int percentWidth = 60;

            CreateMetricRowManualContent(contentPanel, L"🔥 Калории:", lblCaloriesValue, progressBarCalories, lblCaloriesPercent,
                startY + 0 * rowHeight, labelWidth, valueWidth, barWidth, percentWidth, System::Drawing::Color::FromArgb(244, 67, 54));

            CreateMetricRowManualContent(contentPanel, L"🥩 Белки:", lblProteinsValue, progressBarProteins, lblProteinsPercent,
                startY + 1 * rowHeight, labelWidth, valueWidth, barWidth, percentWidth, System::Drawing::Color::FromArgb(76, 175, 80));

            CreateMetricRowManualContent(contentPanel, L"🧈 Жиры:", lblFatsValue, progressBarFats, lblFatsPercent,
                startY + 2 * rowHeight, labelWidth, valueWidth, barWidth, percentWidth, System::Drawing::Color::FromArgb(255, 193, 7));

            CreateMetricRowManualContent(contentPanel, L"🍚 Углеводы:", lblCarbsValue, progressBarCarbs, lblCarbsPercent,
                startY + 3 * rowHeight, labelWidth, valueWidth, barWidth, percentWidth, System::Drawing::Color::FromArgb(33, 150, 243));

            grpKeyMetrics->Controls->Add(contentPanel);
        }

        void CreateMetricRowManualContent(System::Windows::Forms::Panel^ parent, System::String^ label,
            System::Windows::Forms::Label^ valueLabel, NewProgressBar^ bar,
            System::Windows::Forms::Label^ percentLabel, int y, int labelWidth, int valueWidth, int barWidth, int percentWidth, System::Drawing::Color color)
        {
            System::Windows::Forms::Label^ nameLabel = gcnew System::Windows::Forms::Label();
            nameLabel->Text = label;
            nameLabel->Location = System::Drawing::Point(10, y);
            nameLabel->Size = System::Drawing::Size(labelWidth, 70);
            nameLabel->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            nameLabel->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Regular);
            nameLabel->ForeColor = System::Drawing::Color::FromArgb(80, 80, 80);

            valueLabel->Location = System::Drawing::Point(10 + labelWidth + 10, y + 15);
            valueLabel->Size = System::Drawing::Size(valueWidth, 40);
            valueLabel->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            valueLabel->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold);
            valueLabel->ForeColor = color;
            valueLabel->Text = L"0";

            bar->Location = System::Drawing::Point(10 + labelWidth + valueWidth + 20, y + 15);
            bar->Size = System::Drawing::Size(barWidth, 40);
            bar->ForeColor = color;
            bar->Maximum = 100;
            bar->Value = 0;

            percentLabel->Location = System::Drawing::Point(10 + labelWidth + valueWidth + barWidth + 30, y + 15);
            percentLabel->Size = System::Drawing::Size(percentWidth, 40);
            percentLabel->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            percentLabel->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold);
            percentLabel->ForeColor = color;
            percentLabel->Text = L"0%";

            parent->Controls->Add(nameLabel);
            parent->Controls->Add(valueLabel);
            parent->Controls->Add(bar);
            parent->Controls->Add(percentLabel);
        }

        void SetupDynamicsPanel()
        {
            grpDynamicsChart->Text = L" Динамика калорий по дням";
            grpDynamicsChart->Dock = System::Windows::Forms::DockStyle::Fill;
            grpDynamicsChart->Padding = System::Windows::Forms::Padding(15);
            grpDynamicsChart->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold);
            grpDynamicsChart->BackColor = System::Drawing::Color::White;
            grpDynamicsChart->ForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            grpDynamicsChart->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            grpDynamicsChart->Margin = System::Windows::Forms::Padding(5, 5, 5, 5);

            chartDynamics->Dock = System::Windows::Forms::DockStyle::Fill;
            chartDynamics->BackColor = System::Drawing::Color::White;

            chartDynamics->Series->Clear();
            chartDynamics->ChartAreas->Clear();
            chartDynamics->Legends->Clear();
            chartDynamics->Titles->Clear();

            System::Windows::Forms::DataVisualization::Charting::ChartArea^ area = gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea("MainArea");
            area->BackColor = System::Drawing::Color::White;

            area->AxisX->Title = L"Дата";
            area->AxisX->TitleFont = gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold);
            area->AxisX->TitleForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            area->AxisX->LabelStyle->Angle = -45;
            area->AxisX->LabelStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            area->AxisX->LabelStyle->ForeColor = System::Drawing::Color::FromArgb(100, 100, 100);
            area->AxisX->MajorGrid->LineColor = System::Drawing::Color::FromArgb(230, 230, 230);
            area->AxisX->MajorGrid->LineDashStyle = System::Windows::Forms::DataVisualization::Charting::ChartDashStyle::Dash;

            area->AxisY->Title = L"ккал";
            area->AxisY->TitleFont = gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold);
            area->AxisY->TitleForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            area->AxisY->LabelStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            area->AxisY->LabelStyle->ForeColor = System::Drawing::Color::FromArgb(100, 100, 100);
            area->AxisY->MajorGrid->LineColor = System::Drawing::Color::FromArgb(230, 230, 230);
            area->AxisY->MajorGrid->LineDashStyle = System::Windows::Forms::DataVisualization::Charting::ChartDashStyle::Dash;

            chartDynamics->ChartAreas->Add(area);

            System::Windows::Forms::DataVisualization::Charting::Legend^ legend = gcnew System::Windows::Forms::DataVisualization::Charting::Legend();
            legend->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Top;
            legend->Alignment = System::Drawing::StringAlignment::Near;
            legend->BackColor = System::Drawing::Color::White;
            legend->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            chartDynamics->Legends->Add(legend);

            System::Windows::Forms::DataVisualization::Charting::Series^ data = gcnew System::Windows::Forms::DataVisualization::Charting::Series("Потребление");
            data->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::Spline;
            data->BorderWidth = 3;
            data->Color = System::Drawing::Color::FromArgb(52, 152, 219);
            data->BorderDashStyle = System::Windows::Forms::DataVisualization::Charting::ChartDashStyle::Solid;

            data->MarkerStyle = System::Windows::Forms::DataVisualization::Charting::MarkerStyle::Circle;
            data->MarkerSize = 8;
            data->MarkerColor = System::Drawing::Color::FromArgb(52, 152, 219);
            data->MarkerBorderColor = System::Drawing::Color::White;
            data->MarkerBorderWidth = 2;

            data->ShadowOffset = 2;
            data->ShadowColor = System::Drawing::Color::FromArgb(100, 0, 0, 0);

            chartDynamics->Series->Add(data);

            System::Windows::Forms::DataVisualization::Charting::Series^ target = gcnew System::Windows::Forms::DataVisualization::Charting::Series("Норма");
            target->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::Line;
            target->BorderWidth = 2;
            target->BorderDashStyle = System::Windows::Forms::DataVisualization::Charting::ChartDashStyle::Dash;
            target->Color = System::Drawing::Color::FromArgb(231, 76, 60);
            target->ToolTip = "Норма: #VALY ккал";
            chartDynamics->Series->Add(target);

            System::Windows::Forms::DataVisualization::Charting::Title^ title = gcnew System::Windows::Forms::DataVisualization::Charting::Title();
            title->Text = L"📈 Динамика потребления калорий";
            title->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular);
            title->ForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            title->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Top;
            title->Alignment = System::Drawing::ContentAlignment::TopLeft;
            chartDynamics->Titles->Add(title);

            grpDynamicsChart->Controls->Add(chartDynamics);
        }
        void SetupTopProductsPanel()
        {
            grpTopProducts->Text = L"🏆 Топ-10 продуктов по калориям";
            grpTopProducts->Dock = System::Windows::Forms::DockStyle::Fill;
            grpTopProducts->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold);
            grpTopProducts->Padding = System::Windows::Forms::Padding(15);
            grpTopProducts->BackColor = System::Drawing::Color::White;
            grpTopProducts->ForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            grpTopProducts->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            grpTopProducts->Margin = System::Windows::Forms::Padding(5, 5, 5, 5);

            dgvTopProducts->Dock = System::Windows::Forms::DockStyle::Fill;
            dgvTopProducts->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            dgvTopProducts->ReadOnly = true;
            dgvTopProducts->AllowUserToAddRows = false;
            dgvTopProducts->AllowUserToResizeColumns = false;
            dgvTopProducts->AllowUserToResizeRows = false;
            dgvTopProducts->BackgroundColor = System::Drawing::Color::White;
            dgvTopProducts->BorderStyle = System::Windows::Forms::BorderStyle::None;
            dgvTopProducts->RowHeadersVisible = false;
            dgvTopProducts->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            dgvTopProducts->RowTemplate->Height = 38;
            dgvTopProducts->ColumnHeadersHeight = 42;
            dgvTopProducts->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;

            dgvTopProducts->EnableHeadersVisualStyles = false;
            dgvTopProducts->ColumnHeadersDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(106, 43, 61);
            dgvTopProducts->ColumnHeadersDefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(106, 43, 61);
            dgvTopProducts->ColumnHeadersDefaultCellStyle->ForeColor = System::Drawing::Color::White;
            dgvTopProducts->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold);
            dgvTopProducts->ColumnHeadersDefaultCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleCenter;

            dgvTopProducts->DefaultCellStyle->BackColor = System::Drawing::Color::White;
            dgvTopProducts->DefaultCellStyle->ForeColor = System::Drawing::Color::FromArgb(64, 64, 64);
            dgvTopProducts->DefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(206, 113, 113);
            dgvTopProducts->DefaultCellStyle->SelectionForeColor = System::Drawing::Color::White;
            dgvTopProducts->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            dgvTopProducts->DefaultCellStyle->Padding = System::Windows::Forms::Padding(5);

            dgvTopProducts->AlternatingRowsDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(248, 248, 248);

            dgvTopProducts->GridColor = System::Drawing::Color::FromArgb(230, 230, 230);
            dgvTopProducts->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;

            grpTopProducts->Controls->Add(dgvTopProducts);
        }
        void SetupMealDistributionPanel()
        {
            grpMealDistribution->Text = L"🍽️ Распределение калорий по приемам пищи";
            grpMealDistribution->Dock = System::Windows::Forms::DockStyle::Fill;
            grpMealDistribution->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold);
            grpMealDistribution->Padding = System::Windows::Forms::Padding(20);
            grpMealDistribution->BackColor = System::Drawing::Color::White;
            grpMealDistribution->ForeColor = System::Drawing::Color::FromArgb(66, 25, 44);
            grpMealDistribution->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            grpMealDistribution->Margin = System::Windows::Forms::Padding(5, 5, 5, 5);

            mealLayout->Dock = System::Windows::Forms::DockStyle::Fill;
            mealLayout->ColumnCount = 4;
            mealLayout->RowCount = 3;
            mealLayout->Padding = System::Windows::Forms::Padding(15);
            mealLayout->CellBorderStyle = System::Windows::Forms::TableLayoutPanelCellBorderStyle::None;
            mealLayout->BackColor = System::Drawing::Color::White;

            for (int i = 0; i < 3; i++) {
                mealLayout->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 70));
            }

            mealLayout->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 25));
            mealLayout->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 40));
            mealLayout->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 25));
            mealLayout->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 10));

            array<System::String^>^ names = gcnew array<System::String^>(3);
            names[0] = L"🍳 Завтрак";
            names[1] = L"🍝 Обед";
            names[2] = L"🍽️ Ужин";

            for (int i = 0; i < 3; i++)
            {
                mealLabels[i]->Text = names[i];
                mealLabels[i]->Dock = System::Windows::Forms::DockStyle::Fill;
                mealLabels[i]->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
                mealLabels[i]->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Regular);
                mealLabels[i]->ForeColor = mealColors[i];
                mealLabels[i]->Margin = System::Windows::Forms::Padding(8, 0, 8, 0);

                mealValues[i]->Dock = System::Windows::Forms::DockStyle::Fill;
                mealValues[i]->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
                mealValues[i]->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold);
                mealValues[i]->ForeColor = mealColors[i];
                mealValues[i]->Text = L"0 ккал";
                mealValues[i]->Margin = System::Windows::Forms::Padding(8, 0, 8, 0);

                mealBars[i]->Dock = System::Windows::Forms::DockStyle::Fill;
                mealBars[i]->ForeColor = mealColors[i];
                mealBars[i]->Maximum = 100;
                mealBars[i]->Height = 35;
                mealBars[i]->Margin = System::Windows::Forms::Padding(8, 18, 8, 18);

                mealPercents[i]->Dock = System::Windows::Forms::DockStyle::Fill;
                mealPercents[i]->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
                mealPercents[i]->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold);
                mealPercents[i]->ForeColor = mealColors[i];
                mealPercents[i]->Text = L"0%";
                mealPercents[i]->Margin = System::Windows::Forms::Padding(8, 0, 8, 0);

                mealLayout->Controls->Add(mealLabels[i], 0, i);
                mealLayout->Controls->Add(mealValues[i], 1, i);
                mealLayout->Controls->Add(mealBars[i], 2, i);
                mealLayout->Controls->Add(mealPercents[i], 3, i);
            }

            grpMealDistribution->Controls->Add(mealLayout);
        }
        void SetupCharts()
        {
            chartNutrients->Series->Clear();
            chartNutrients->ChartAreas->Clear();
            chartNutrients->Legends->Clear();

            System::Windows::Forms::DataVisualization::Charting::Series^ pie = gcnew System::Windows::Forms::DataVisualization::Charting::Series("БЖУ");
            pie->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::Pie;
            pie->IsValueShownAsLabel = true;
            pie->Label = "#PERCENT{P1}";
            pie->LegendText = "#AXISLABEL";
            pie->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            pie->LabelForeColor = System::Drawing::Color::White;

            pie->Points->AddY(0);
            pie->Points[0]->AxisLabel = L"Белки";
            pie->Points[0]->Color = System::Drawing::Color::FromArgb(76, 175, 80);

            pie->Points->AddY(0);
            pie->Points[1]->AxisLabel = L"Жиры";
            pie->Points[1]->Color = System::Drawing::Color::FromArgb(255, 193, 7);

            pie->Points->AddY(0);
            pie->Points[2]->AxisLabel = L"Углеводы";
            pie->Points[2]->Color = System::Drawing::Color::FromArgb(33, 150, 243);

            chartNutrients->Series->Add(pie);

            System::Windows::Forms::DataVisualization::Charting::Legend^ pieLegend = gcnew System::Windows::Forms::DataVisualization::Charting::Legend();
            pieLegend->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Bottom;
            pieLegend->Alignment = System::Drawing::StringAlignment::Center;
            pieLegend->BackColor = System::Drawing::Color::White;
            pieLegend->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            chartNutrients->Legends->Add(pieLegend);

            System::Windows::Forms::DataVisualization::Charting::ChartArea^ pieArea = gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea();
            pieArea->BackColor = System::Drawing::Color::White;
            pieArea->Position->Auto = true;
            pieArea->InnerPlotPosition->Auto = true;
            chartNutrients->ChartAreas->Add(pieArea);
        }
        void SetupEventHandlers()
        {
            cmbPeriod->SelectedIndexChanged += gcnew System::EventHandler(this, &StatisticsForm::cmbPeriod_SelectedIndexChanged);
            btnRefresh->Click += gcnew System::EventHandler(this, &StatisticsForm::btnRefresh_Click);
            btnExportPDF->Click += gcnew System::EventHandler(this, &StatisticsForm::btnExportPDF_Click);
            btnSettings->Click += gcnew System::EventHandler(this, &StatisticsForm::btnSettings_Click);

            backgroundWorker->DoWork += gcnew System::ComponentModel::DoWorkEventHandler(this, &StatisticsForm::backgroundWorker_DoWork);
            backgroundWorker->RunWorkerCompleted += gcnew System::ComponentModel::RunWorkerCompletedEventHandler(this, &StatisticsForm::backgroundWorker_RunWorkerCompleted);

            printDocument->PrintPage += gcnew System::Drawing::Printing::PrintPageEventHandler(this, &StatisticsForm::printDocument_PrintPage);
        }

        void LoadUserSettings()
        {
            int cal = 0;
            double prot = 0, fat = 0, carb = 0;

            if (DatabaseManager::GetUserSettings(cal, prot, fat, carb))
            {
                targetCalories = cal;
                targetProteins = prot;
                targetFats = fat;
                targetCarbs = carb;
            }
            else
            {
                targetCalories = 2200;
                targetProteins = 110;
                targetFats = 70;
                targetCarbs = 250;
            }
        }
        void LoadStatistics(System::DateTime startDate, System::DateTime endDate)
        {
            if (!backgroundWorker->IsBusy)
            {
                currentStartDate = startDate;
                currentEndDate = endDate;

                array<System::DateTime>^ dates = gcnew array<System::DateTime>(2);
                dates[0] = startDate;
                dates[1] = endDate;
                backgroundWorker->RunWorkerAsync(dates);
            }
        }

        void UpdateUI()
        {
            if (dailyStats == nullptr || daysCount == 0) return;

            double avgCal = 0, avgProt = 0, avgFat = 0, avgCarb = 0;

            for each (System::Collections::Generic::KeyValuePair<System::DateTime, TotalFoodNutrients^> ^ stat in dailyStats)
            {
                avgCal += stat->Value->GetTotalCalories();
                avgProt += stat->Value->GetTotalProteins();
                avgFat += stat->Value->GetTotalFats();
                avgCarb += stat->Value->GetTotalCarbs();
            }

            avgCal /= daysCount;
            avgProt /= daysCount;
            avgFat /= daysCount;
            avgCarb /= daysCount;

            UpdateMetric(lblCaloriesValue, progressBarCalories, lblCaloriesPercent, avgCal, targetCalories, L" ккал", System::Drawing::Color::FromArgb(244, 67, 54));
            UpdateMetric(lblProteinsValue, progressBarProteins, lblProteinsPercent, avgProt, targetProteins, L" г", System::Drawing::Color::FromArgb(76, 175, 80));
            UpdateMetric(lblFatsValue, progressBarFats, lblFatsPercent, avgFat, targetFats, L" г", System::Drawing::Color::FromArgb(255, 193, 7));
            UpdateMetric(lblCarbsValue, progressBarCarbs, lblCarbsPercent, avgCarb, targetCarbs, L" г", System::Drawing::Color::FromArgb(33, 150, 243));

            UpdateNutrientsChart();
            UpdateDynamicsChart();
            UpdateTopProducts();
            UpdateMealDistribution();
        }

        void UpdateMetric(System::Windows::Forms::Label^ valueLabel, NewProgressBar^ bar, System::Windows::Forms::Label^ percentLabel,
            double current, double target, System::String^ unit, System::Drawing::Color color)
        {
            valueLabel->Text = System::Math::Round(current, 1).ToString() + unit;
            int percent = (int)System::Math::Min((current / target) * 100, 100.0);
            bar->Value = percent;
            percentLabel->Text = percent.ToString() + L"%";
            bar->ForeColor = (current > target) ? System::Drawing::Color::OrangeRed : color;
        }
        void UpdateNutrientsChart()
        {
            if (dailyStats == nullptr || daysCount == 0) return;

            double prot = 0, fat = 0, carb = 0;

            for each (System::Collections::Generic::KeyValuePair<System::DateTime, TotalFoodNutrients^> ^ stat in dailyStats)
            {
                prot += stat->Value->GetTotalProteins();
                fat += stat->Value->GetTotalFats();
                carb += stat->Value->GetTotalCarbs();
            }

            System::Windows::Forms::DataVisualization::Charting::Series^ pie = chartNutrients->Series["БЖУ"];
            double protKcal = prot * 4;
            double fatKcal = fat * 9;
            double carbKcal = carb * 4;
            double totalKcal = protKcal + fatKcal + carbKcal;

            pie->Points[0]->SetValueY(protKcal);
            pie->Points[0]->AxisLabel = System::String::Format(L"Белки: {0:F0} ккал", protKcal);
            pie->Points[1]->SetValueY(fatKcal);
            pie->Points[1]->AxisLabel = System::String::Format(L"Жиры: {0:F0} ккал", fatKcal);
            pie->Points[2]->SetValueY(carbKcal);
            pie->Points[2]->AxisLabel = System::String::Format(L"Углеводы: {0:F0} ккал", carbKcal);

            grpNutrientsChart->Text = System::String::Format(L" Соотношение БЖУ (всего: {0:F0} ккал)", totalKcal);
        }
        void UpdateDynamicsChart()
        {
            if (dailyStats == nullptr) return;

            System::Windows::Forms::DataVisualization::Charting::Series^ data = chartDynamics->Series["Потребление"];
            System::Windows::Forms::DataVisualization::Charting::Series^ target = chartDynamics->Series["Норма"];

            data->Points->Clear();
            target->Points->Clear();

            array<System::DateTime>^ dates = gcnew array<System::DateTime>(dailyStats->Count);
            int idx = 0;
            for each (System::Collections::Generic::KeyValuePair<System::DateTime, TotalFoodNutrients^> ^ kvp in dailyStats)
            {
                dates[idx++] = kvp->Key;
            }
            System::Array::Sort(dates);

            int interval = System::Math::Max(1, dates->Length / 10);
            chartDynamics->ChartAreas[0]->AxisX->Interval = interval;

            for (int i = 0; i < dates->Length; i++)
            {
                TotalFoodNutrients^ stats = dailyStats[dates[i]];
                System::Windows::Forms::DataVisualization::Charting::DataPoint^ point = gcnew System::Windows::Forms::DataVisualization::Charting::DataPoint();
                point->SetValueXY(dates[i].ToString(L"dd.MM"), (double)stats->GetTotalCalories());
                point->ToolTip = dates[i].ToString(L"dd.MM.yyyy") + L": " + stats->GetTotalCalories().ToString() + L" ккал";
                data->Points->Add(point);
            }

            if (dates->Length > 0)
            {
                target->Points->AddXY(dates[0].ToString(L"dd.MM"), (double)targetCalories);
                target->Points->AddXY(dates[dates->Length - 1].ToString(L"dd.MM"), (double)targetCalories);
            }
        }
        void UpdateTopProducts()
        {
            if (productStats == nullptr || productStats->Count == 0)
            {
                dgvTopProducts->Rows->Clear();
                return;
            }

            System::Collections::Generic::List<System::Collections::Generic::KeyValuePair<System::String^, double>>^ list =
                gcnew System::Collections::Generic::List<System::Collections::Generic::KeyValuePair<System::String^, double>>();

            for each (System::Collections::Generic::KeyValuePair<System::String^, double> ^ kvp in productStats)
            {
                list->Add(System::Collections::Generic::KeyValuePair<System::String^, double>(kvp->Key, kvp->Value));
            }

            for (int i = 0; i < list->Count - 1; i++)
            {
                for (int j = i + 1; j < list->Count; j++)
                {
                    if (list[i].Value < list[j].Value)
                    {
                        System::Collections::Generic::KeyValuePair<System::String^, double> temp = list[i];
                        list[i] = list[j];
                        list[j] = temp;
                    }
                }
            }

            dgvTopProducts->Columns->Clear();
            dgvTopProducts->Columns->Add("Rank", L"#");
            dgvTopProducts->Columns->Add("Product", L"Продукт");
            dgvTopProducts->Columns->Add("Calories", L"ккал");
            dgvTopProducts->Columns->Add("Percent", L"%");

            dgvTopProducts->Columns["Rank"]->Width = 45;
            dgvTopProducts->Columns["Product"]->Width = 180;
            dgvTopProducts->Columns["Calories"]->Width = 80;
            dgvTopProducts->Columns["Percent"]->Width = 70;

            dgvTopProducts->Rows->Clear();

            double total = 0;
            for each (System::Collections::Generic::KeyValuePair<System::String^, double> item in list) total += item.Value;

            int rank = 1;
            for each (System::Collections::Generic::KeyValuePair<System::String^, double> item in list)
            {
                if (rank > 10) break;
                double percent = total > 0 ? (item.Value / total) * 100 : 0;

                int row = dgvTopProducts->Rows->Add();
                dgvTopProducts->Rows[row]->Cells["Rank"]->Value = rank.ToString();
                dgvTopProducts->Rows[row]->Cells["Product"]->Value = item.Key;
                dgvTopProducts->Rows[row]->Cells["Calories"]->Value = System::Math::Round(item.Value, 0).ToString();
                dgvTopProducts->Rows[row]->Cells["Percent"]->Value = System::Math::Round(percent, 1).ToString() + L"%";
                rank++;
            }
        }
        void UpdateMealDistribution()
        {
            if (mealStats == nullptr) return;

            double total = 0;
            for (int i = 0; i < 3; i++) total += mealStats[i];

            if (total > 0)
            {
                for (int i = 0; i < 3; i++)
                {
                    mealValues[i]->Text = System::Math::Round(mealStats[i], 0).ToString() + L" ккал";
                    int percent = (int)((mealStats[i] / total) * 100);
                    mealBars[i]->Value = percent;
                    mealPercents[i]->Text = percent.ToString() + L"%";
                }
            }
            else
            {
                for (int i = 0; i < 3; i++)
                {
                    mealValues[i]->Text = L"0 ккал";
                    mealBars[i]->Value = 0;
                    mealPercents[i]->Text = L"0%";
                }
            }
        }

        void ShowSettingsDialog()
        {
            if (settingsForm != nullptr && !settingsForm->IsDisposed)
            {
                settingsForm->Close();
                settingsForm = nullptr;
            }

            settingsForm = gcnew System::Windows::Forms::Form();
            settingsForm->Text = L"Настройки целевых норм";
            settingsForm->Size = System::Drawing::Size(420, 320);
            settingsForm->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            settingsForm->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            settingsForm->MaximizeBox = false;
            settingsForm->MinimizeBox = false;
            settingsForm->BackColor = System::Drawing::Color::White;
            settingsForm->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);

            System::Windows::Forms::TableLayoutPanel^ layout = gcnew System::Windows::Forms::TableLayoutPanel();
            layout->Dock = System::Windows::Forms::DockStyle::Fill;
            layout->Padding = System::Windows::Forms::Padding(25);
            layout->ColumnCount = 2;
            layout->RowCount = 5;
            layout->BackColor = System::Drawing::Color::White;

            for (int i = 0; i < 2; i++) layout->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 45));
            for (int i = 0; i < 5; i++) layout->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Absolute, 45));

            settingsNumCalories = gcnew System::Windows::Forms::NumericUpDown();
            settingsNumCalories->Minimum = 4;
            settingsNumCalories->Maximum = 17000;
            settingsNumCalories->Value = targetCalories;
            settingsNumCalories->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);

            settingsNumProteins = gcnew System::Windows::Forms::NumericUpDown();
            settingsNumProteins->Minimum = 1;
            settingsNumProteins->Maximum = 1000;
            settingsNumProteins->Value = (System::Decimal)targetProteins;
            settingsNumProteins->DecimalPlaces = 1;
            settingsNumProteins->Increment = (System::Decimal)0.5;
            settingsNumProteins->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);

            settingsNumFats = gcnew System::Windows::Forms::NumericUpDown();
            settingsNumFats->Minimum = 1;
            settingsNumFats->Maximum = 1000;
            settingsNumFats->Value = (System::Decimal)targetFats;
            settingsNumFats->DecimalPlaces = 1;
            settingsNumFats->Increment = (System::Decimal)0.5;
            settingsNumFats->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);

            settingsNumCarbs = gcnew System::Windows::Forms::NumericUpDown();
            settingsNumCarbs->Minimum = 1;
            settingsNumCarbs->Maximum = 1000;
            settingsNumCarbs->Value = (System::Decimal)targetCarbs;
            settingsNumCarbs->DecimalPlaces = 1;
            settingsNumCarbs->Increment = (System::Decimal)0.5;
            settingsNumCarbs->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);

            System::Windows::Forms::Button^ btnSave = gcnew System::Windows::Forms::Button();
            btnSave->Text = L"Сохранить";
            btnSave->BackColor = System::Drawing::Color::FromArgb(46, 204, 113);
            btnSave->ForeColor = System::Drawing::Color::White;
            btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnSave->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold);
            btnSave->Cursor = System::Windows::Forms::Cursors::Hand;
            btnSave->Size = System::Drawing::Size(95, 36);

            System::Windows::Forms::Button^ btnCancel = gcnew System::Windows::Forms::Button();
            btnCancel->Text = L"Отмена";
            btnCancel->BackColor = System::Drawing::Color::FromArgb(149, 165, 166);
            btnCancel->ForeColor = System::Drawing::Color::White;
            btnCancel->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnCancel->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            btnCancel->Cursor = System::Windows::Forms::Cursors::Hand;
            btnCancel->Size = System::Drawing::Size(95, 36);

            System::Windows::Forms::Label^ lblCal = gcnew System::Windows::Forms::Label();
            lblCal->Text = L"Калории (ккал/день):";
            lblCal->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            lblCal->TextAlign = System::Drawing::ContentAlignment::MiddleRight;

            System::Windows::Forms::Label^ lblProt = gcnew System::Windows::Forms::Label();
            lblProt->Text = L"Белки (г/день):";
            lblProt->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            lblProt->TextAlign = System::Drawing::ContentAlignment::MiddleRight;

            System::Windows::Forms::Label^ lblFat = gcnew System::Windows::Forms::Label();
            lblFat->Text = L"Жиры (г/день):";
            lblFat->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            lblFat->TextAlign = System::Drawing::ContentAlignment::MiddleRight;

            System::Windows::Forms::Label^ lblCarb = gcnew System::Windows::Forms::Label();
            lblCarb->Text = L"Углеводы (г/день):";
            lblCarb->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            lblCarb->TextAlign = System::Drawing::ContentAlignment::MiddleRight;

            layout->Controls->Add(lblCal, 0, 0);
            layout->Controls->Add(settingsNumCalories, 1, 0);
            layout->Controls->Add(lblProt, 0, 1);
            layout->Controls->Add(settingsNumProteins, 1, 1);
            layout->Controls->Add(lblFat, 0, 2);
            layout->Controls->Add(settingsNumFats, 1, 2);
            layout->Controls->Add(lblCarb, 0, 3);
            layout->Controls->Add(settingsNumCarbs, 1, 3);

            System::Windows::Forms::FlowLayoutPanel^ buttonPanel = gcnew System::Windows::Forms::FlowLayoutPanel();
            buttonPanel->Height = 50;
            buttonPanel->FlowDirection = System::Windows::Forms::FlowDirection::LeftToRight;
            buttonPanel->Controls->Add(btnSave);
            buttonPanel->Controls->Add(btnCancel);
            buttonPanel->Margin = System::Windows::Forms::Padding(0, 10, 0, 0);

            layout->Controls->Add(buttonPanel, 1, 4);

            settingsForm->Controls->Add(layout);

            btnSave->Click += gcnew System::EventHandler(this, &StatisticsForm::OnSettingsSave);
            btnCancel->Click += gcnew System::EventHandler(this, &StatisticsForm::OnSettingsCancel);

            settingsForm->ShowDialog(this);

            delete settingsForm;
            settingsForm = nullptr;
        }
        void OnSettingsSave(Object^ sender, System::EventArgs^ e)
        {
            targetCalories = (int)settingsNumCalories->Value;
            targetProteins = (double)settingsNumProteins->Value;
            targetFats = (double)settingsNumFats->Value;
            targetCarbs = (double)settingsNumCarbs->Value;

            DatabaseManager::SaveUserSettings(targetCalories, targetProteins, targetFats, targetCarbs);
            UpdateUI();

            if (settingsForm != nullptr)
            {
                settingsForm->Close();
            }
        }
        void OnSettingsCancel(Object^ sender, System::EventArgs^ e)
        {
            if (settingsForm != nullptr)
            {
                settingsForm->Close();
            }
        }

        void ExportToPDF()
        {
            try
            {
                printPreviewDialog->Document = printDocument;
                printPreviewDialog->ShowDialog(this);
            }
            catch (System::Exception^)
            {
                System::Windows::Forms::MessageBox::Show(L"Ошибка экспорта", L"Ошибка", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
            }
        }
        void printDocument_PrintPage(Object^ sender, System::Drawing::Printing::PrintPageEventArgs^ e)
        {
            System::Drawing::Graphics^ g = e->Graphics;
            int y = 50;

            System::Drawing::Font^ titleFont = gcnew System::Drawing::Font(L"Arial", 16, System::Drawing::FontStyle::Bold);
            System::Drawing::Font^ headerFont = gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold);
            System::Drawing::Font^ normalFont = gcnew System::Drawing::Font(L"Arial", 10);

            g->DrawString(L"Статистика питания", titleFont, System::Drawing::Brushes::Black, 50, y);
            y += 35;

            g->DrawString(System::String::Format(L"Период: {0:dd.MM.yyyy} - {1:dd.MM.yyyy}", currentStartDate, currentEndDate),
                headerFont, System::Drawing::Brushes::Black, 50, y);
            y += 35;

            g->DrawString(L"Средние показатели:", headerFont, System::Drawing::Brushes::Black, 50, y);
            y += 28;

            g->DrawString(System::String::Format(L"Калории: {0:F0} / {1} ккал", GetAverageCalories(), targetCalories),
                normalFont, System::Drawing::Brushes::Black, 50, y);
            y += 24;
            g->DrawString(System::String::Format(L"Белки: {0:F1} / {1:F0} г", GetAverageProteins(), targetProteins),
                normalFont, System::Drawing::Brushes::Black, 50, y);
            y += 24;
            g->DrawString(System::String::Format(L"Жиры: {0:F1} / {1:F0} г", GetAverageFats(), targetFats),
                normalFont, System::Drawing::Brushes::Black, 50, y);
            y += 24;
            g->DrawString(System::String::Format(L"Углеводы: {0:F1} / {1:F0} г", GetAverageCarbs(), targetCarbs),
                normalFont, System::Drawing::Brushes::Black, 50, y);
            y += 40;

            g->DrawString(L"Топ продуктов:", headerFont, System::Drawing::Brushes::Black, 50, y);
            y += 28;

            if (productStats != nullptr)
            {
                System::Collections::Generic::List<System::Collections::Generic::KeyValuePair<System::String^, double>>^ list =
                    gcnew System::Collections::Generic::List<System::Collections::Generic::KeyValuePair<System::String^, double>>();

                for each (System::Collections::Generic::KeyValuePair<System::String^, double> ^ kvp in productStats)
                {
                    list->Add(System::Collections::Generic::KeyValuePair<System::String^, double>(kvp->Key, kvp->Value));
                }

                for (int i = 0; i < list->Count - 1; i++)
                {
                    for (int j = i + 1; j < list->Count; j++)
                    {
                        if (list[i].Value < list[j].Value)
                        {
                            System::Collections::Generic::KeyValuePair<System::String^, double> temp = list[i];
                            list[i] = list[j];
                            list[j] = temp;
                        }
                    }
                }

                int rank = 1;
                for each (System::Collections::Generic::KeyValuePair<System::String^, double> item in list)
                {
                    if (rank > 10) break;
                    g->DrawString(System::String::Format(L"{0}. {1} - {2:F0} ккал", rank++, item.Key, item.Value),
                        normalFont, System::Drawing::Brushes::Black, 70, y);
                    y += 24;
                }
            }

            e->HasMorePages = false;

            delete titleFont;
            delete headerFont;
            delete normalFont;
        }

        double GetAverageCalories() { if (dailyStats == nullptr || daysCount == 0) return 0; double s = 0; for each (auto stat in dailyStats) s += stat.Value->GetTotalCalories(); return s / daysCount; }
        double GetAverageProteins() { if (dailyStats == nullptr || daysCount == 0) return 0; double s = 0; for each (auto stat in dailyStats) s += stat.Value->GetTotalProteins(); return s / daysCount; }
        double GetAverageFats() { if (dailyStats == nullptr || daysCount == 0) return 0; double s = 0; for each (auto stat in dailyStats) s += stat.Value->GetTotalFats(); return s / daysCount; }
        double GetAverageCarbs() { if (dailyStats == nullptr || daysCount == 0) return 0; double s = 0; for each (auto stat in dailyStats) s += stat.Value->GetTotalCarbs(); return s / daysCount; }

        void cmbPeriod_SelectedIndexChanged(Object^ sender, System::EventArgs^ e)
        {
            System::DateTime today = System::DateTime::Today;
            switch (cmbPeriod->SelectedIndex)
            {
            case 0:
                dtpStartDate->Value = today; dtpEndDate->Value = today;
                dtpStartDate->Enabled = false; dtpEndDate->Enabled = false;
                break;
            case 1:
                dtpStartDate->Value = today.AddDays(-7); dtpEndDate->Value = today;
                dtpStartDate->Enabled = false; dtpEndDate->Enabled = false;
                break;
            case 2:
                dtpStartDate->Value = today.AddDays(-30); dtpEndDate->Value = today;
                dtpStartDate->Enabled = false; dtpEndDate->Enabled = false;
                break;
            case 3:
                dtpStartDate->Enabled = true; dtpEndDate->Enabled = true;
                break;
            }
            LoadStatistics(dtpStartDate->Value, dtpEndDate->Value);
        }

        void btnRefresh_Click(Object^ sender, System::EventArgs^ e) { LoadStatistics(dtpStartDate->Value, dtpEndDate->Value); }
        void btnExportPDF_Click(Object^ sender, System::EventArgs^ e) { ExportToPDF(); }
        void btnSettings_Click(Object^ sender, System::EventArgs^ e) { ShowSettingsDialog(); }

        void backgroundWorker_DoWork(Object^ sender, System::ComponentModel::DoWorkEventArgs^ e)
        {
            array<System::DateTime>^ dates = safe_cast<array<System::DateTime>^>(e->Argument);
            System::DateTime start = dates[0], end = dates[1];

            dailyStats = gcnew System::Collections::Generic::Dictionary<System::DateTime, TotalFoodNutrients^>();
            productStats = gcnew System::Collections::Generic::Dictionary<System::String^, double>();
            mealStats = gcnew array<double>(3);
            daysCount = 0;

            for (System::DateTime date = start; date <= end; date = date.AddDays(1))
            {
                int cal = 0; double prot = 0, fat = 0, carb = 0;

                for (int mealType = 1; mealType <= 3; mealType++)
                {
                    System::Data::DataTable^ meals = DatabaseManager::GetMealByDateAndType(mealType, date);
                    for each (System::Data::DataRow ^ row in meals->Rows)
                    {
                        int c = Convert::ToInt32(row["Калории"]);
                        double p = Convert::ToDouble(row["Белки"]);
                        double f = Convert::ToDouble(row["Жиры"]);
                        double cb = Convert::ToDouble(row["Углеводы"]);
                        System::String^ name = row["Продукт"]->ToString();

                        cal += c; prot += p; fat += f; carb += cb;

                        if (productStats->ContainsKey(name)) productStats[name] += c;
                        else productStats->Add(name, (double)c);

                        mealStats[mealType - 1] += c;
                    }
                }
                dailyStats->Add(date, gcnew TotalFoodNutrients(cal, prot, fat, carb));
                daysCount++;
            }

            array<Object^>^ result = gcnew array<Object^>(4);

            result[0] = dailyStats;
            result[1] = productStats;
            result[2] = mealStats;
            result[3] = daysCount;

            e->Result = result;
        }
        void backgroundWorker_RunWorkerCompleted(Object^ sender, System::ComponentModel::RunWorkerCompletedEventArgs^ e)
        {
            if (e->Error != nullptr)
            {
                System::Windows::Forms::MessageBox::Show(L"Ошибка: " + e->Error->Message, L"Ошибка", System::Windows::Forms::MessageBoxButtons::OK, System::Windows::Forms::MessageBoxIcon::Error);
                return;
            }
            array<Object^>^ result = safe_cast<array<Object^>^>(e->Result);
            dailyStats = safe_cast<System::Collections::Generic::Dictionary<System::DateTime, TotalFoodNutrients^>^>(result[0]);
            productStats = safe_cast<System::Collections::Generic::Dictionary<System::String^, double>^>(result[1]);
            mealStats = safe_cast<array<double>^>(result[2]);
            daysCount = safe_cast<int>(result[3]);
            UpdateUI();
        }
    };
}

#endif