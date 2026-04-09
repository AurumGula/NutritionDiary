#pragma once

#ifndef DiaryForm_H
#define DiaryForm_H

#include "EditForm.h"
#using <System.Windows.Forms.DataVisualization.dll>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Data::OleDb;
using namespace System::Windows::Forms::DataVisualization::Charting;

namespace Zoje {

	public ref class DiaryForm : public System::Windows::Forms::Form
	{
	private: Product^ product;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ nutritionChart;
	private: EditForm^ editForm;

	public:
		DiaryForm(void)
		{
			InitializeComponent();
			LoadIconsToBtns();
			SetDateFormat();
			LoadProductsToDataGridView();
			LoadMealsFromDB();
			UpdateChart();
			ApplyNewStyleToDataGridViews();

		}

	protected:
		~DiaryForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Panel^ panel4;
	private: System::Windows::Forms::DateTimePicker^ dateTimePicker1;
	private: System::Windows::Forms::Panel^ panel3;
	private: System::Windows::Forms::Panel^ panel5;
	private: System::Windows::Forms::DataGridView^ dataGridViewBreakfast;
	private: System::Windows::Forms::Panel^ panel6;
	private: System::Windows::Forms::DataGridView^ dataGridViewLunch;
	private: System::Windows::Forms::Panel^ panel7;
	private: System::Windows::Forms::DataGridView^ dataGridViewDinner;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ labelBreakfast;
	private: System::Windows::Forms::Label^ labelLunch;
	private: System::Windows::Forms::Button^ btnDinnerAdd;
	private: System::Windows::Forms::Button^ btnLunchAdd;
	private: System::Windows::Forms::Button^ btnBreakfastAdd;
	private: System::Windows::Forms::DataGridView^ dataGridViewProducts;
	private: System::Windows::Forms::Panel^ panel9;
	private: System::Windows::Forms::Panel^ panel8;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Panel^ panel11;
	private: System::Windows::Forms::Panel^ panel10;
	private: System::Windows::Forms::Panel^ panel12;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::TextBox^ txtWeight;
	private: System::Windows::Forms::TextBox^ txtCalories;
	private: System::Windows::Forms::TextBox^ txtCarbs;
	private: System::Windows::Forms::TextBox^ txtFats;
	private: System::Windows::Forms::TextBox^ txtProteins;
	private: System::Windows::Forms::TextBox^ txtProductName;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Button^ btnBreakfastEdit;
	private: System::Windows::Forms::Button^ btnBreakfastDelete;
	private: System::Windows::Forms::Button^ btnLunchEdit;
	private: System::Windows::Forms::Button^ btnDinnerEdit;
	private: System::Windows::Forms::Button^ btnLunchDelete;
	private: System::Windows::Forms::Button^ btnDinnerDelete;

	private:
		System::ComponentModel::Container^ components;

	private: void LoadIconsToBtns() {
		btnBreakfastAdd->Image = Image::FromFile("icons\\addIcon.png");
		btnDinnerAdd->Image = Image::FromFile("icons\\addIcon.png");
		btnLunchAdd->Image = Image::FromFile("icons\\addIcon.png");

		btnBreakfastDelete->Image = Image::FromFile("icons\\deletebtn.png");
		btnDinnerDelete->Image = Image::FromFile("icons\\deletebtn.png");
		btnLunchDelete->Image = Image::FromFile("icons\\deletebtn.png");

		btnBreakfastEdit->Image = Image::FromFile("icons\\editbtn.png");
		btnDinnerEdit->Image = Image::FromFile("icons\\editbtn.png");
		btnLunchEdit->Image = Image::FromFile("icons\\editbtn.png");
	}

	private: void ApplyNewStyleToDataGridViews()
	{
		ApplyNewStyleToDataGridView(dataGridViewBreakfast);
		ApplyNewStyleToDataGridView(dataGridViewLunch);
		ApplyNewStyleToDataGridView(dataGridViewDinner);
		ApplyNewStyleToDataGridView(dataGridViewProducts);
	}

	private: void ApplyNewStyleToDataGridView(DataGridView^ dgv)
	{
		dgv->ReadOnly = true;
		dgv->AllowUserToAddRows = false;
		dgv->AllowUserToDeleteRows = false;
		dgv->BackgroundColor = System::Drawing::Color::White;
		dgv->BorderStyle = System::Windows::Forms::BorderStyle::None;
		dgv->RowHeadersVisible = false;
		dgv->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
		dgv->RowTemplate->Height = 35;
		dgv->ColumnHeadersHeight = 35;
		dgv->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
		dgv->AllowUserToResizeColumns = false;
		dgv->AllowUserToResizeRows = false;
		dgv->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::None;
		dgv->EnableHeadersVisualStyles = false;

		dgv->ColumnHeadersDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(66, 25, 44);
		dgv->ColumnHeadersDefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(66, 25, 44);
		dgv->ColumnHeadersDefaultCellStyle->ForeColor = System::Drawing::Color::White;
		dgv->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold);
		dgv->ColumnHeadersDefaultCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleCenter;

		dgv->DefaultCellStyle->BackColor = System::Drawing::Color::White;
		dgv->DefaultCellStyle->ForeColor = System::Drawing::Color::FromArgb(64, 64, 64);
		dgv->DefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(206, 113, 113);
		dgv->DefaultCellStyle->SelectionForeColor = System::Drawing::Color::White;
		dgv->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
		dgv->DefaultCellStyle->Padding = System::Windows::Forms::Padding(5);
		dgv->DefaultCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;

		dgv->AlternatingRowsDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(248, 248, 248);
		dgv->GridColor = System::Drawing::Color::FromArgb(230, 230, 230);
		dgv->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;

		if (dgv->Columns->Count >= 7)
		{
			dgv->Columns[0]->Visible = false;
			dgv->Columns[1]->Width = 68;
			dgv->Columns[2]->Width = 35;
			dgv->Columns[3]->Width = 42;
			dgv->Columns[4]->Width = 50;
			dgv->Columns[5]->Width = 52;
			dgv->Columns[6]->Width = 73;

			dgv->Columns[2]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
			dgv->Columns[3]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
			dgv->Columns[4]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
			dgv->Columns[5]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
			dgv->Columns[6]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;

			dgv->Columns[1]->HeaderText = L"Продукт";
			dgv->Columns[2]->HeaderText = L"Вес";
			dgv->Columns[3]->HeaderText = L"ккал";
			dgv->Columns[4]->HeaderText = L"Белки";
			dgv->Columns[5]->HeaderText = L"Жиры";
			dgv->Columns[6]->HeaderText = L"Углеводы";

			dgv->Columns[1]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleLeft;
			dgv->Columns[2]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
			dgv->Columns[3]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
			dgv->Columns[4]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
			dgv->Columns[5]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
			dgv->Columns[6]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
		}

		if (dgv == dataGridViewProducts && dgv->Columns->Count >= 5)
		{
			dgv->Columns[0]->Visible = false;
			dgv->Columns[1]->Width = 100;
			dgv->Columns[2]->Width = 50;
			dgv->Columns[3]->Width = 55;
			dgv->Columns[4]->Width = 75;
			dgv->Columns[5]->Width = 50;

			dgv->Columns[1]->HeaderText = L"Продукт";
			dgv->Columns[2]->HeaderText = L"Белки";
			dgv->Columns[3]->HeaderText = L"Жиры";
			dgv->Columns[4]->HeaderText = L"Углеводы";
			dgv->Columns[5]->HeaderText = L"ккал";

			dgv->Columns[2]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
			dgv->Columns[3]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
			dgv->Columns[4]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
			dgv->Columns[5]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
		}

		for each (DataGridViewColumn ^ col in dgv->Columns)
		{
			col->SortMode = DataGridViewColumnSortMode::NotSortable;
		}
	}

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea1 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			   System::Windows::Forms::DataVisualization::Charting::Legend^ legend1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Legend());
			   System::Windows::Forms::DataVisualization::Charting::Title^ title1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Title());
			   System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(DiaryForm::typeid));
			   System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			   System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle2 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			   System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle3 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			   System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle4 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			   System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle5 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			   System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle6 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			   this->panel1 = (gcnew System::Windows::Forms::Panel());
			   this->dateTimePicker1 = (gcnew System::Windows::Forms::DateTimePicker());
			   this->panel2 = (gcnew System::Windows::Forms::Panel());
			   this->panel4 = (gcnew System::Windows::Forms::Panel());
			   this->panel8 = (gcnew System::Windows::Forms::Panel());
			   this->panel12 = (gcnew System::Windows::Forms::Panel());
			   this->txtWeight = (gcnew System::Windows::Forms::TextBox());
			   this->txtCalories = (gcnew System::Windows::Forms::TextBox());
			   this->txtCarbs = (gcnew System::Windows::Forms::TextBox());
			   this->txtFats = (gcnew System::Windows::Forms::TextBox());
			   this->txtProteins = (gcnew System::Windows::Forms::TextBox());
			   this->txtProductName = (gcnew System::Windows::Forms::TextBox());
			   this->panel9 = (gcnew System::Windows::Forms::Panel());
			   this->label7 = (gcnew System::Windows::Forms::Label());
			   this->label6 = (gcnew System::Windows::Forms::Label());
			   this->label5 = (gcnew System::Windows::Forms::Label());
			   this->label4 = (gcnew System::Windows::Forms::Label());
			   this->label3 = (gcnew System::Windows::Forms::Label());
			   this->label2 = (gcnew System::Windows::Forms::Label());
			   this->dataGridViewProducts = (gcnew System::Windows::Forms::DataGridView());
			   this->panel10 = (gcnew System::Windows::Forms::Panel());
			   this->panel11 = (gcnew System::Windows::Forms::Panel());
			   this->label8 = (gcnew System::Windows::Forms::Label());
			   this->panel3 = (gcnew System::Windows::Forms::Panel());
			   this->nutritionChart = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
			   this->panel5 = (gcnew System::Windows::Forms::Panel());
			   this->btnBreakfastDelete = (gcnew System::Windows::Forms::Button());
			   this->btnBreakfastEdit = (gcnew System::Windows::Forms::Button());
			   this->btnBreakfastAdd = (gcnew System::Windows::Forms::Button());
			   this->labelBreakfast = (gcnew System::Windows::Forms::Label());
			   this->dataGridViewBreakfast = (gcnew System::Windows::Forms::DataGridView());
			   this->panel6 = (gcnew System::Windows::Forms::Panel());
			   this->btnLunchDelete = (gcnew System::Windows::Forms::Button());
			   this->btnLunchEdit = (gcnew System::Windows::Forms::Button());
			   this->btnLunchAdd = (gcnew System::Windows::Forms::Button());
			   this->labelLunch = (gcnew System::Windows::Forms::Label());
			   this->dataGridViewLunch = (gcnew System::Windows::Forms::DataGridView());
			   this->panel7 = (gcnew System::Windows::Forms::Panel());
			   this->btnDinnerDelete = (gcnew System::Windows::Forms::Button());
			   this->btnDinnerEdit = (gcnew System::Windows::Forms::Button());
			   this->btnDinnerAdd = (gcnew System::Windows::Forms::Button());
			   this->label1 = (gcnew System::Windows::Forms::Label());
			   this->dataGridViewDinner = (gcnew System::Windows::Forms::DataGridView());
			   this->panel1->SuspendLayout();
			   this->panel4->SuspendLayout();
			   this->panel8->SuspendLayout();
			   this->panel12->SuspendLayout();
			   this->panel9->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewProducts))->BeginInit();
			   this->panel11->SuspendLayout();
			   this->panel3->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nutritionChart))->BeginInit();
			   this->panel5->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewBreakfast))->BeginInit();
			   this->panel6->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewLunch))->BeginInit();
			   this->panel7->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewDinner))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // panel1
			   // 
			   this->panel1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				   static_cast<System::Int32>(static_cast<System::Byte>(44)));
			   this->panel1->Controls->Add(this->dateTimePicker1);
			   this->panel1->Dock = System::Windows::Forms::DockStyle::Top;
			   this->panel1->Location = System::Drawing::Point(0, 0);
			   this->panel1->Name = L"panel1";
			   this->panel1->Size = System::Drawing::Size(1113, 38);
			   this->panel1->TabIndex = 0;
			   // 
			   // dateTimePicker1
			   // 
			   this->dateTimePicker1->CalendarFont = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular,
				   System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			   this->dateTimePicker1->CalendarMonthBackground = System::Drawing::Color::MistyRose;
			   this->dateTimePicker1->CalendarTitleBackColor = System::Drawing::Color::MistyRose;
			   this->dateTimePicker1->CustomFormat = L"dd.MM.yyyy";
			   this->dateTimePicker1->Dock = System::Windows::Forms::DockStyle::Right;
			   this->dateTimePicker1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->dateTimePicker1->Location = System::Drawing::Point(813, 0);
			   this->dateTimePicker1->Name = L"dateTimePicker1";
			   this->dateTimePicker1->Size = System::Drawing::Size(300, 38);
			   this->dateTimePicker1->TabIndex = 0;
			   this->dateTimePicker1->Value = System::DateTime(2025, 9, 13, 17, 3, 2, 886);
			   // 
			   // panel2
			   // 
			   this->panel2->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				   static_cast<System::Int32>(static_cast<System::Byte>(44)));
			   this->panel2->Dock = System::Windows::Forms::DockStyle::Bottom;
			   this->panel2->Location = System::Drawing::Point(0, 553);
			   this->panel2->Name = L"panel2";
			   this->panel2->Size = System::Drawing::Size(1113, 38);
			   this->panel2->TabIndex = 1;
			   // 
			   // panel4
			   // 
			   this->panel4->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->panel4->Controls->Add(this->panel8);
			   this->panel4->Controls->Add(this->dataGridViewProducts);
			   this->panel4->Controls->Add(this->panel10);
			   this->panel4->Controls->Add(this->panel11);
			   this->panel4->Dock = System::Windows::Forms::DockStyle::Left;
			   this->panel4->Location = System::Drawing::Point(0, 38);
			   this->panel4->Name = L"panel4";
			   this->panel4->Size = System::Drawing::Size(350, 515);
			   this->panel4->TabIndex = 3;
			   // 
			   // panel8
			   // 
			   this->panel8->Controls->Add(this->panel12);
			   this->panel8->Controls->Add(this->panel9);
			   this->panel8->Dock = System::Windows::Forms::DockStyle::Bottom;
			   this->panel8->Location = System::Drawing::Point(0, 204);
			   this->panel8->Name = L"panel8";
			   this->panel8->Size = System::Drawing::Size(350, 311);
			   this->panel8->TabIndex = 1;
			   // 
			   // panel12
			   // 
			   this->panel12->Controls->Add(this->txtWeight);
			   this->panel12->Controls->Add(this->txtCalories);
			   this->panel12->Controls->Add(this->txtCarbs);
			   this->panel12->Controls->Add(this->txtFats);
			   this->panel12->Controls->Add(this->txtProteins);
			   this->panel12->Controls->Add(this->txtProductName);
			   this->panel12->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panel12->Location = System::Drawing::Point(148, 0);
			   this->panel12->Name = L"panel12";
			   this->panel12->Size = System::Drawing::Size(202, 311);
			   this->panel12->TabIndex = 3;
			   // 
			   // txtWeight
			   // 
			   this->txtWeight->BackColor = System::Drawing::SystemColors::Window;
			   this->txtWeight->Dock = System::Windows::Forms::DockStyle::Top;
			   this->txtWeight->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->txtWeight->Location = System::Drawing::Point(0, 187);
			   this->txtWeight->Multiline = true;
			   this->txtWeight->Name = L"txtWeight";
			   this->txtWeight->Size = System::Drawing::Size(202, 33);
			   this->txtWeight->TabIndex = 5;
			   this->txtWeight->TextChanged += gcnew System::EventHandler(this, &DiaryForm::txtWeight_TextChanged);
			   this->txtWeight->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &DiaryForm::txtWeight_KeyPress);
			   // 
			   // txtCalories
			   // 
			   this->txtCalories->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->txtCalories->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtCalories->Dock = System::Windows::Forms::DockStyle::Top;
			   this->txtCalories->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->txtCalories->Location = System::Drawing::Point(0, 154);
			   this->txtCalories->Multiline = true;
			   this->txtCalories->Name = L"txtCalories";
			   this->txtCalories->ReadOnly = true;
			   this->txtCalories->Size = System::Drawing::Size(202, 33);
			   this->txtCalories->TabIndex = 4;
			   // 
			   // txtCarbs
			   // 
			   this->txtCarbs->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->txtCarbs->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtCarbs->Dock = System::Windows::Forms::DockStyle::Top;
			   this->txtCarbs->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->txtCarbs->Location = System::Drawing::Point(0, 121);
			   this->txtCarbs->Multiline = true;
			   this->txtCarbs->Name = L"txtCarbs";
			   this->txtCarbs->ReadOnly = true;
			   this->txtCarbs->Size = System::Drawing::Size(202, 33);
			   this->txtCarbs->TabIndex = 3;
			   // 
			   // txtFats
			   // 
			   this->txtFats->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->txtFats->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtFats->Dock = System::Windows::Forms::DockStyle::Top;
			   this->txtFats->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->txtFats->Location = System::Drawing::Point(0, 88);
			   this->txtFats->Multiline = true;
			   this->txtFats->Name = L"txtFats";
			   this->txtFats->ReadOnly = true;
			   this->txtFats->Size = System::Drawing::Size(202, 33);
			   this->txtFats->TabIndex = 2;
			   // 
			   // txtProteins
			   // 
			   this->txtProteins->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->txtProteins->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtProteins->Dock = System::Windows::Forms::DockStyle::Top;
			   this->txtProteins->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->txtProteins->Location = System::Drawing::Point(0, 55);
			   this->txtProteins->Multiline = true;
			   this->txtProteins->Name = L"txtProteins";
			   this->txtProteins->ReadOnly = true;
			   this->txtProteins->Size = System::Drawing::Size(202, 33);
			   this->txtProteins->TabIndex = 1;
			   // 
			   // txtProductName
			   // 
			   this->txtProductName->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->txtProductName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->txtProductName->Dock = System::Windows::Forms::DockStyle::Top;
			   this->txtProductName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->txtProductName->Location = System::Drawing::Point(0, 0);
			   this->txtProductName->Multiline = true;
			   this->txtProductName->Name = L"txtProductName";
			   this->txtProductName->ReadOnly = true;
			   this->txtProductName->Size = System::Drawing::Size(202, 55);
			   this->txtProductName->TabIndex = 0;
			   // 
			   // panel9
			   // 
			   this->panel9->Controls->Add(this->label7);
			   this->panel9->Controls->Add(this->label6);
			   this->panel9->Controls->Add(this->label5);
			   this->panel9->Controls->Add(this->label4);
			   this->panel9->Controls->Add(this->label3);
			   this->panel9->Controls->Add(this->label2);
			   this->panel9->Dock = System::Windows::Forms::DockStyle::Left;
			   this->panel9->Location = System::Drawing::Point(0, 0);
			   this->panel9->Name = L"panel9";
			   this->panel9->Size = System::Drawing::Size(148, 311);
			   this->panel9->TabIndex = 2;
			   // 
			   // label7
			   // 
			   this->label7->Dock = System::Windows::Forms::DockStyle::Top;
			   this->label7->Font = (gcnew System::Drawing::Font(L"Arial", 16, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label7->Location = System::Drawing::Point(0, 187);
			   this->label7->Name = L"label7";
			   this->label7->Size = System::Drawing::Size(148, 33);
			   this->label7->TabIndex = 5;
			   this->label7->Text = L"Вес:";
			   this->label7->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			   // 
			   // label6
			   // 
			   this->label6->Dock = System::Windows::Forms::DockStyle::Top;
			   this->label6->Font = (gcnew System::Drawing::Font(L"Arial", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label6->Location = System::Drawing::Point(0, 154);
			   this->label6->Name = L"label6";
			   this->label6->Size = System::Drawing::Size(148, 33);
			   this->label6->TabIndex = 4;
			   this->label6->Text = L"Калории:";
			   this->label6->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			   // 
			   // label5
			   // 
			   this->label5->Dock = System::Windows::Forms::DockStyle::Top;
			   this->label5->Font = (gcnew System::Drawing::Font(L"Arial", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label5->Location = System::Drawing::Point(0, 121);
			   this->label5->Name = L"label5";
			   this->label5->Size = System::Drawing::Size(148, 33);
			   this->label5->TabIndex = 3;
			   this->label5->Text = L"Углеводы:";
			   this->label5->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			   // 
			   // label4
			   // 
			   this->label4->Dock = System::Windows::Forms::DockStyle::Top;
			   this->label4->Font = (gcnew System::Drawing::Font(L"Arial", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label4->Location = System::Drawing::Point(0, 88);
			   this->label4->Name = L"label4";
			   this->label4->Size = System::Drawing::Size(148, 33);
			   this->label4->TabIndex = 2;
			   this->label4->Text = L"Жиры:";
			   this->label4->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			   // 
			   // label3
			   // 
			   this->label3->Dock = System::Windows::Forms::DockStyle::Top;
			   this->label3->Font = (gcnew System::Drawing::Font(L"Arial", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label3->Location = System::Drawing::Point(0, 55);
			   this->label3->Name = L"label3";
			   this->label3->Size = System::Drawing::Size(148, 33);
			   this->label3->TabIndex = 1;
			   this->label3->Text = L"Белки:";
			   this->label3->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			   // 
			   // label2
			   // 
			   this->label2->Dock = System::Windows::Forms::DockStyle::Top;
			   this->label2->Font = (gcnew System::Drawing::Font(L"Arial", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label2->Location = System::Drawing::Point(0, 0);
			   this->label2->Name = L"label2";
			   this->label2->Size = System::Drawing::Size(148, 55);
			   this->label2->TabIndex = 0;
			   this->label2->Text = L"Название продукта:";
			   this->label2->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			   // 
			   // dataGridViewProducts
			   // 
			   this->dataGridViewProducts->AllowUserToAddRows = false;
			   this->dataGridViewProducts->AllowUserToDeleteRows = false;
			   this->dataGridViewProducts->BackgroundColor = System::Drawing::Color::White;
			   this->dataGridViewProducts->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dataGridViewProducts->Dock = System::Windows::Forms::DockStyle::Top;
			   this->dataGridViewProducts->Location = System::Drawing::Point(0, 32);
			   this->dataGridViewProducts->Name = L"dataGridViewProducts";
			   this->dataGridViewProducts->ReadOnly = true;
			   this->dataGridViewProducts->RowHeadersVisible = false;
			   this->dataGridViewProducts->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dataGridViewProducts->Size = System::Drawing::Size(350, 140);
			   this->dataGridViewProducts->TabIndex = 1;
			   this->dataGridViewProducts->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &DiaryForm::dataGridViewProducts_CellClick);
			   // 
			   // panel10
			   // 
			   this->panel10->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				   static_cast<System::Int32>(static_cast<System::Byte>(44)));
			   this->panel10->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->panel10->Location = System::Drawing::Point(0, 204);
			   this->panel10->Name = L"panel10";
			   this->panel10->Size = System::Drawing::Size(350, 311);
			   this->panel10->TabIndex = 3;
			   // 
			   // panel11
			   // 
			   this->panel11->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				   static_cast<System::Int32>(static_cast<System::Byte>(44)));
			   this->panel11->Controls->Add(this->label8);
			   this->panel11->Dock = System::Windows::Forms::DockStyle::Top;
			   this->panel11->Location = System::Drawing::Point(0, 0);
			   this->panel11->Name = L"panel11";
			   this->panel11->Size = System::Drawing::Size(350, 32);
			   this->panel11->TabIndex = 2;
			   // 
			   // label8
			   // 
			   this->label8->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->label8->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			   this->label8->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label8->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			   this->label8->Location = System::Drawing::Point(0, 0);
			   this->label8->Name = L"label8";
			   this->label8->Size = System::Drawing::Size(350, 32);
			   this->label8->TabIndex = 3;
			   this->label8->Text = L"СПИСОК ПРОДУКТОВ";
			   this->label8->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			   this->label8->UseMnemonic = false;
			   // 
			   // panel3
			   // 
			   this->panel3->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->panel3->Controls->Add(this->nutritionChart);
			   this->panel3->Dock = System::Windows::Forms::DockStyle::Right;
			   this->panel3->Location = System::Drawing::Point(670, 38);
			   this->panel3->Name = L"panel3";
			   this->panel3->Size = System::Drawing::Size(443, 515);
			   this->panel3->TabIndex = 4;
			   // 
			   // nutritionChart
			   // 
			   this->nutritionChart->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->nutritionChart->BorderlineColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)),
				   static_cast<System::Int32>(static_cast<System::Byte>(158)), static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->nutritionChart->BorderSkin->PageColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)),
				   static_cast<System::Int32>(static_cast<System::Byte>(158)), static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   chartArea1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   chartArea1->Name = L"MainArea";
			   this->nutritionChart->ChartAreas->Add(chartArea1);
			   this->nutritionChart->Dock = System::Windows::Forms::DockStyle::Fill;
			   legend1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   legend1->BorderColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   legend1->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Bottom;
			   legend1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			   legend1->IsTextAutoFit = false;
			   legend1->Name = L"Legend1";
			   legend1->TableStyle = System::Windows::Forms::DataVisualization::Charting::LegendTableStyle::Wide;
			   this->nutritionChart->Legends->Add(legend1);
			   this->nutritionChart->Location = System::Drawing::Point(0, 0);
			   this->nutritionChart->Name = L"nutritionChart";
			   this->nutritionChart->Palette = System::Windows::Forms::DataVisualization::Charting::ChartColorPalette::None;
			   this->nutritionChart->Size = System::Drawing::Size(443, 515);
			   this->nutritionChart->TabIndex = 0;
			   this->nutritionChart->Text = L" ";
			   title1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold));
			   title1->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(60)), static_cast<System::Int32>(static_cast<System::Byte>(60)),
				   static_cast<System::Int32>(static_cast<System::Byte>(80)));
			   title1->Name = L"Title1";
			   title1->Text = L"Распределение калорий по нутриентам";
			   this->nutritionChart->Titles->Add(title1);
			   // 
			   // panel5
			   // 
			   this->panel5->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				   static_cast<System::Int32>(static_cast<System::Byte>(44)));
			   this->panel5->Controls->Add(this->btnBreakfastDelete);
			   this->panel5->Controls->Add(this->btnBreakfastEdit);
			   this->panel5->Controls->Add(this->btnBreakfastAdd);
			   this->panel5->Controls->Add(this->labelBreakfast);
			   this->panel5->Dock = System::Windows::Forms::DockStyle::Top;
			   this->panel5->Location = System::Drawing::Point(350, 38);
			   this->panel5->Name = L"panel5";
			   this->panel5->Size = System::Drawing::Size(320, 32);
			   this->panel5->TabIndex = 5;
			   // 
			   // btnBreakfastDelete
			   // 
			   this->btnBreakfastDelete->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnBreakfastDelete->FlatAppearance->BorderSize = 0;
			   this->btnBreakfastDelete->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnBreakfastDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnBreakfastDelete->Location = System::Drawing::Point(218, 0);
			   this->btnBreakfastDelete->Name = L"btnBreakfastDelete";
			   this->btnBreakfastDelete->Size = System::Drawing::Size(34, 32);
			   this->btnBreakfastDelete->TabIndex = 4;
			   this->btnBreakfastDelete->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnBreakfastDelete->UseVisualStyleBackColor = true;
			   this->btnBreakfastDelete->Click += gcnew System::EventHandler(this, &DiaryForm::btnBreakfastDelete_Click);
			   // 
			   // btnBreakfastEdit
			   // 
			   this->btnBreakfastEdit->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnBreakfastEdit->FlatAppearance->BorderSize = 0;
			   this->btnBreakfastEdit->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnBreakfastEdit->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnBreakfastEdit->Location = System::Drawing::Point(252, 0);
			   this->btnBreakfastEdit->Name = L"btnBreakfastEdit";
			   this->btnBreakfastEdit->Size = System::Drawing::Size(34, 32);
			   this->btnBreakfastEdit->TabIndex = 3;
			   this->btnBreakfastEdit->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnBreakfastEdit->UseVisualStyleBackColor = true;
			   this->btnBreakfastEdit->Click += gcnew System::EventHandler(this, &DiaryForm::btnBreakfastEdit_Click);
			   // 
			   // btnBreakfastAdd
			   // 
			   this->btnBreakfastAdd->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnBreakfastAdd->FlatAppearance->BorderSize = 0;
			   this->btnBreakfastAdd->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnBreakfastAdd->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnBreakfastAdd->Location = System::Drawing::Point(286, 0);
			   this->btnBreakfastAdd->Name = L"btnBreakfastAdd";
			   this->btnBreakfastAdd->Size = System::Drawing::Size(34, 32);
			   this->btnBreakfastAdd->TabIndex = 2;
			   this->btnBreakfastAdd->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnBreakfastAdd->UseVisualStyleBackColor = true;
			   this->btnBreakfastAdd->Click += gcnew System::EventHandler(this, &DiaryForm::btnBreakfastAdd_Click);
			   // 
			   // labelBreakfast
			   // 
			   this->labelBreakfast->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->labelBreakfast->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			   this->labelBreakfast->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->labelBreakfast->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			   this->labelBreakfast->Location = System::Drawing::Point(0, 0);
			   this->labelBreakfast->Name = L"labelBreakfast";
			   this->labelBreakfast->Size = System::Drawing::Size(320, 32);
			   this->labelBreakfast->TabIndex = 1;
			   this->labelBreakfast->Text = L"ЗАВТРАК";
			   this->labelBreakfast->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			   this->labelBreakfast->UseMnemonic = false;
			   // 
			   // dataGridViewBreakfast
			   // 
			   this->dataGridViewBreakfast->AllowUserToAddRows = false;
			   this->dataGridViewBreakfast->AllowUserToDeleteRows = false;
			   this->dataGridViewBreakfast->BackgroundColor = System::Drawing::Color::White;
			   this->dataGridViewBreakfast->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dataGridViewBreakfast->Dock = System::Windows::Forms::DockStyle::Top;
			   this->dataGridViewBreakfast->Location = System::Drawing::Point(350, 70);
			   this->dataGridViewBreakfast->Name = L"dataGridViewBreakfast";
			   this->dataGridViewBreakfast->ReadOnly = true;
			   this->dataGridViewBreakfast->RowHeadersVisible = false;
			   this->dataGridViewBreakfast->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dataGridViewBreakfast->Size = System::Drawing::Size(320, 140);
			   this->dataGridViewBreakfast->TabIndex = 6;
			   // 
			   // panel6
			   // 
			   this->panel6->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				   static_cast<System::Int32>(static_cast<System::Byte>(44)));
			   this->panel6->Controls->Add(this->btnLunchDelete);
			   this->panel6->Controls->Add(this->btnLunchEdit);
			   this->panel6->Controls->Add(this->btnLunchAdd);
			   this->panel6->Controls->Add(this->labelLunch);
			   this->panel6->Dock = System::Windows::Forms::DockStyle::Top;
			   this->panel6->Location = System::Drawing::Point(350, 210);
			   this->panel6->Name = L"panel6";
			   this->panel6->Size = System::Drawing::Size(320, 32);
			   this->panel6->TabIndex = 7;
			   // 
			   // btnLunchDelete
			   // 
			   this->btnLunchDelete->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnLunchDelete->FlatAppearance->BorderSize = 0;
			   this->btnLunchDelete->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnLunchDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnLunchDelete->Location = System::Drawing::Point(218, 0);
			   this->btnLunchDelete->Name = L"btnLunchDelete";
			   this->btnLunchDelete->Size = System::Drawing::Size(34, 32);
			   this->btnLunchDelete->TabIndex = 5;
			   this->btnLunchDelete->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnLunchDelete->UseVisualStyleBackColor = true;
			   this->btnLunchDelete->Click += gcnew System::EventHandler(this, &DiaryForm::btnLunchDelete_Click);
			   // 
			   // btnLunchEdit
			   // 
			   this->btnLunchEdit->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnLunchEdit->FlatAppearance->BorderSize = 0;
			   this->btnLunchEdit->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnLunchEdit->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnLunchEdit->Location = System::Drawing::Point(252, 0);
			   this->btnLunchEdit->Name = L"btnLunchEdit";
			   this->btnLunchEdit->Size = System::Drawing::Size(34, 32);
			   this->btnLunchEdit->TabIndex = 4;
			   this->btnLunchEdit->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnLunchEdit->UseVisualStyleBackColor = true;
			   this->btnLunchEdit->Click += gcnew System::EventHandler(this, &DiaryForm::btnLunchEdit_Click);
			   // 
			   // btnLunchAdd
			   // 
			   this->btnLunchAdd->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnLunchAdd->FlatAppearance->BorderSize = 0;
			   this->btnLunchAdd->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnLunchAdd->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnLunchAdd->Location = System::Drawing::Point(286, 0);
			   this->btnLunchAdd->Name = L"btnLunchAdd";
			   this->btnLunchAdd->Size = System::Drawing::Size(34, 32);
			   this->btnLunchAdd->TabIndex = 2;
			   this->btnLunchAdd->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnLunchAdd->UseVisualStyleBackColor = true;
			   this->btnLunchAdd->Click += gcnew System::EventHandler(this, &DiaryForm::btnLunchAdd_Click);
			   // 
			   // labelLunch
			   // 
			   this->labelLunch->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->labelLunch->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			   this->labelLunch->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->labelLunch->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			   this->labelLunch->Location = System::Drawing::Point(0, 0);
			   this->labelLunch->Name = L"labelLunch";
			   this->labelLunch->Size = System::Drawing::Size(320, 32);
			   this->labelLunch->TabIndex = 1;
			   this->labelLunch->Text = L"ОБЕД";
			   this->labelLunch->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			   this->labelLunch->UseMnemonic = false;
			   // 
			   // dataGridViewLunch
			   // 
			   this->dataGridViewLunch->AllowUserToAddRows = false;
			   this->dataGridViewLunch->AllowUserToDeleteRows = false;
			   this->dataGridViewLunch->BackgroundColor = System::Drawing::Color::White;
			   this->dataGridViewLunch->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dataGridViewLunch->Dock = System::Windows::Forms::DockStyle::Top;
			   this->dataGridViewLunch->Location = System::Drawing::Point(350, 242);
			   this->dataGridViewLunch->Name = L"dataGridViewLunch";
			   this->dataGridViewLunch->ReadOnly = true;
			   this->dataGridViewLunch->RowHeadersVisible = false;
			   this->dataGridViewLunch->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dataGridViewLunch->Size = System::Drawing::Size(320, 140);
			   this->dataGridViewLunch->TabIndex = 8;
			   // 
			   // panel7
			   // 
			   this->panel7->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				   static_cast<System::Int32>(static_cast<System::Byte>(44)));
			   this->panel7->Controls->Add(this->btnDinnerDelete);
			   this->panel7->Controls->Add(this->btnDinnerEdit);
			   this->panel7->Controls->Add(this->btnDinnerAdd);
			   this->panel7->Controls->Add(this->label1);
			   this->panel7->Dock = System::Windows::Forms::DockStyle::Top;
			   this->panel7->Location = System::Drawing::Point(350, 382);
			   this->panel7->Name = L"panel7";
			   this->panel7->Size = System::Drawing::Size(320, 32);
			   this->panel7->TabIndex = 9;
			   // 
			   // btnDinnerDelete
			   // 
			   this->btnDinnerDelete->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnDinnerDelete->FlatAppearance->BorderSize = 0;
			   this->btnDinnerDelete->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnDinnerDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnDinnerDelete->Location = System::Drawing::Point(218, 0);
			   this->btnDinnerDelete->Name = L"btnDinnerDelete";
			   this->btnDinnerDelete->Size = System::Drawing::Size(34, 32);
			   this->btnDinnerDelete->TabIndex = 5;
			   this->btnDinnerDelete->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnDinnerDelete->UseVisualStyleBackColor = true;
			   this->btnDinnerDelete->Click += gcnew System::EventHandler(this, &DiaryForm::btnDinnerDelete_Click);
			   // 
			   // btnDinnerEdit
			   // 
			   this->btnDinnerEdit->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnDinnerEdit->FlatAppearance->BorderSize = 0;
			   this->btnDinnerEdit->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnDinnerEdit->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnDinnerEdit->Location = System::Drawing::Point(252, 0);
			   this->btnDinnerEdit->Name = L"btnDinnerEdit";
			   this->btnDinnerEdit->Size = System::Drawing::Size(34, 32);
			   this->btnDinnerEdit->TabIndex = 4;
			   this->btnDinnerEdit->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnDinnerEdit->UseVisualStyleBackColor = true;
			   this->btnDinnerEdit->Click += gcnew System::EventHandler(this, &DiaryForm::btnDinnerEdit_Click);
			   // 
			   // btnDinnerAdd
			   // 
			   this->btnDinnerAdd->Dock = System::Windows::Forms::DockStyle::Right;
			   this->btnDinnerAdd->FlatAppearance->BorderSize = 0;
			   this->btnDinnerAdd->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnDinnerAdd->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 30, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::World,
				   static_cast<System::Byte>(204)));
			   this->btnDinnerAdd->Location = System::Drawing::Point(286, 0);
			   this->btnDinnerAdd->Name = L"btnDinnerAdd";
			   this->btnDinnerAdd->Size = System::Drawing::Size(34, 32);
			   this->btnDinnerAdd->TabIndex = 1;
			   this->btnDinnerAdd->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			   this->btnDinnerAdd->UseVisualStyleBackColor = true;
			   this->btnDinnerAdd->Click += gcnew System::EventHandler(this, &DiaryForm::btnDinnerAdd_Click_1);
			   // 
			   // label1
			   // 
			   this->label1->Dock = System::Windows::Forms::DockStyle::Fill;
			   this->label1->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			   this->label1->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(204)));
			   this->label1->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			   this->label1->Location = System::Drawing::Point(0, 0);
			   this->label1->Name = L"label1";
			   this->label1->Size = System::Drawing::Size(320, 32);
			   this->label1->TabIndex = 0;
			   this->label1->Text = L"УЖИН";
			   this->label1->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			   this->label1->UseMnemonic = false;
			   // 
			   // dataGridViewDinner
			   // 
			   this->dataGridViewDinner->AllowUserToAddRows = false;
			   this->dataGridViewDinner->AllowUserToDeleteRows = false;
			   this->dataGridViewDinner->BackgroundColor = System::Drawing::Color::White;
			   this->dataGridViewDinner->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dataGridViewDinner->Dock = System::Windows::Forms::DockStyle::Top;
			   this->dataGridViewDinner->Location = System::Drawing::Point(350, 414);
			   this->dataGridViewDinner->Name = L"dataGridViewDinner";
			   this->dataGridViewDinner->ReadOnly = true;
			   this->dataGridViewDinner->RowHeadersVisible = false;
			   this->dataGridViewDinner->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dataGridViewDinner->Size = System::Drawing::Size(320, 140);
			   this->dataGridViewDinner->TabIndex = 10;
			   // 
			   // DiaryForm
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				   static_cast<System::Int32>(static_cast<System::Byte>(151)));
			   this->ClientSize = System::Drawing::Size(1113, 591);
			   this->Controls->Add(this->dataGridViewDinner);
			   this->Controls->Add(this->panel7);
			   this->Controls->Add(this->dataGridViewLunch);
			   this->Controls->Add(this->panel6);
			   this->Controls->Add(this->dataGridViewBreakfast);
			   this->Controls->Add(this->panel5);
			   this->Controls->Add(this->panel3);
			   this->Controls->Add(this->panel4);
			   this->Controls->Add(this->panel2);
			   this->Controls->Add(this->panel1);
			   this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			   this->Name = L"DiaryForm";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->panel1->ResumeLayout(false);
			   this->panel4->ResumeLayout(false);
			   this->panel8->ResumeLayout(false);
			   this->panel12->ResumeLayout(false);
			   this->panel12->PerformLayout();
			   this->panel9->ResumeLayout(false);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewProducts))->EndInit();
			   this->panel11->ResumeLayout(false);
			   this->panel3->ResumeLayout(false);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nutritionChart))->EndInit();
			   this->panel5->ResumeLayout(false);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewBreakfast))->EndInit();
			   this->panel6->ResumeLayout(false);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewLunch))->EndInit();
			   this->panel7->ResumeLayout(false);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridViewDinner))->EndInit();
			   this->ResumeLayout(false);
		   }
#pragma endregion

	private: System::Void SetDateFormat()
	{
		dateTimePicker1->Format = DateTimePickerFormat::Custom;
		dateTimePicker1->CustomFormat = "dd.MM.yyyy";
		dateTimePicker1->ShowUpDown = false;
		dateTimePicker1->Value = DateTime::Now;
		dateTimePicker1->ValueChanged += gcnew System::EventHandler(this, &DiaryForm::dateTimePicker1_ValueChanged);
	}
	private: System::Void dateTimePicker1_ValueChanged(System::Object^ sender, System::EventArgs^ e)
	{
		LoadMealsFromDB();
		UpdateChart();
	}

	private: System::Void LoadProductsToDataGridView()
	{
		try
		{
			DataTable^ dt = DatabaseManager::GetAllProducts();
			FillProductsDataGridView(dt);
		}
		catch (Exception^ ex)
		{
			MessageBox::Show("Ошибка загрузки продуктов: " + ex->Message);
		}
	}
	private: System::Void FillProductsDataGridView(DataTable^ table)
	{
		dataGridViewProducts->AutoGenerateColumns = false;
		dataGridViewProducts->Columns->Clear();

		DataGridViewTextBoxColumn^ colId = gcnew DataGridViewTextBoxColumn();
		colId->Name = L"ProductID";
		colId->DataPropertyName = L"ProductID";
		colId->Visible = false;

		DataGridViewTextBoxColumn^ colName = gcnew DataGridViewTextBoxColumn();
		colName->Name = L"ProductName";
		colName->HeaderText = L"Продукт";
		colName->DataPropertyName = L"ProductName";
		colName->Width = 140;

		DataGridViewTextBoxColumn^ colProteins = gcnew DataGridViewTextBoxColumn();
		colProteins->Name = L"Proteins";
		colProteins->HeaderText = L"Белки";
		colProteins->DataPropertyName = L"Proteins";
		colProteins->Width = 50;
		colProteins->DefaultCellStyle->Format = L"F1";
		colProteins->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;

		DataGridViewTextBoxColumn^ colFats = gcnew DataGridViewTextBoxColumn();
		colFats->Name = L"Fats";
		colFats->HeaderText = L"Жиры";
		colFats->DataPropertyName = L"Fats";
		colFats->Width = 50;
		colFats->DefaultCellStyle->Format = L"F1";
		colFats->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;

		DataGridViewTextBoxColumn^ colCarbs = gcnew DataGridViewTextBoxColumn();
		colCarbs->Name = L"Carbohydrates";
		colCarbs->HeaderText = L"Углеводы";
		colCarbs->DataPropertyName = L"Carbohydrates";
		colCarbs->Width = 60;
		colCarbs->DefaultCellStyle->Format = L"F1";
		colCarbs->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;

		DataGridViewTextBoxColumn^ colCalories = gcnew DataGridViewTextBoxColumn();
		colCalories->Name = L"Calories";
		colCalories->HeaderText = L"ккал";
		colCalories->DataPropertyName = L"Calories";
		colCalories->Width = 50;
		colCalories->DefaultCellStyle->Format = L"F0";
		colCalories->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;

		dataGridViewProducts->Columns->AddRange(gcnew cli::array<DataGridViewColumn^> {
			colId, colName, colProteins, colFats, colCarbs, colCalories
		});

		dataGridViewProducts->DataSource = table;
	}
	private: System::Void dataGridViewProducts_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
	{
		if (e->RowIndex >= 0)
		{
			DataGridViewRow^ row = dataGridViewProducts->Rows[e->RowIndex];

			String^ productName = row->Cells["ProductName"]->Value->ToString();
			double proteins = Convert::ToDouble(row->Cells["Proteins"]->Value);
			double fats = Convert::ToDouble(row->Cells["Fats"]->Value);
			double carbs = Convert::ToDouble(row->Cells["Carbohydrates"]->Value);
			double calories = Convert::ToDouble(row->Cells["Calories"]->Value);

			product = gcnew Product(productName, proteins, fats, carbs, calories, 100);

			txtProductName->Text = productName;
			txtProteins->Text = proteins.ToString("F1");
			txtFats->Text = fats.ToString("F1");
			txtCarbs->Text = carbs.ToString("F1");
			txtCalories->Text = calories.ToString("F1");
			txtWeight->Text = "100";
		}
	}

	private: System::Void txtWeight_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (product != nullptr)
		{
			int weight;
			if (Int32::TryParse(txtWeight->Text, weight) && weight > 0)
			{
				txtProteins->Text = (product->GetProt() * (weight / 100.0)).ToString("F1");
				txtFats->Text = (product->GetFats() * (weight / 100.0)).ToString("F1");
				txtCarbs->Text = (product->GetCarbs() * (weight / 100.0)).ToString("F1");
				txtCalories->Text = (product->GetCalories() * (weight / 100.0)).ToString("F1");
			}
		}
	}
	private: System::Void MaskForTxtbIsDigit(System::Windows::Forms::KeyPressEventArgs^ letter)
	{
		if (!Char::IsDigit(letter->KeyChar) && !Char::IsControl(letter->KeyChar))
		{
			letter->Handled = true;
		}
		if (letter->KeyChar == '\r')
		{
			letter->Handled = true;
		}
	}
	private: System::Void txtWeight_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		MaskForTxtbIsDigit(e);
		if (txtWeight->Text->Length == 0 && e->KeyChar == '0')
		{
			e->Handled = true;
			return;
		}
	}

	private: System::Void btnBreakfastAdd_Click(System::Object^ sender, System::EventArgs^ e)
	{
		AddMeal(1);
	}
	private: System::Void btnLunchAdd_Click(System::Object^ sender, System::EventArgs^ e)
	{
		AddMeal(2);
	}
	private: System::Void btnDinnerAdd_Click_1(System::Object^ sender, System::EventArgs^ e)
	{
		AddMeal(3);
	}

	private: System::Void btnBreakfastEdit_Click(System::Object^ sender, System::EventArgs^ e)
	{
		EditMeal(dataGridViewBreakfast);
	}
	private: System::Void btnLunchEdit_Click(System::Object^ sender, System::EventArgs^ e)
	{
		EditMeal(dataGridViewLunch);
	}
	private: System::Void btnDinnerEdit_Click(System::Object^ sender, System::EventArgs^ e)
	{
		EditMeal(dataGridViewDinner);
	}

	private: System::Void btnBreakfastDelete_Click(System::Object^ sender, System::EventArgs^ e)
	{
		DeleteMeal(dataGridViewBreakfast);
	}
	private: System::Void btnLunchDelete_Click(System::Object^ sender, System::EventArgs^ e)
	{
		DeleteMeal(dataGridViewLunch);
	}
	private: System::Void btnDinnerDelete_Click(System::Object^ sender, System::EventArgs^ e)
	{
		DeleteMeal(dataGridViewDinner);
	}

	private: System::Void AddMeal(int mealType)
	{
		if (product != nullptr)
		{
			int weight;
			if (!Int32::TryParse(txtWeight->Text, weight) || weight <= 0)
			{
				MessageBox::Show("Введите корректный вес продукта", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}

			String^ name = product->GetName();
			Double prot, fats, carbs, calories;

			Double::TryParse(txtProteins->Text, prot);
			Double::TryParse(txtFats->Text, fats);
			Double::TryParse(txtCarbs->Text, carbs);
			Double::TryParse(txtCalories->Text, calories);

			if (DatabaseManager::AddMeal(name, prot, fats, carbs, calories, weight, mealType, dateTimePicker1->Value))
			{
				MessageBox::Show("Прием пищи добавлен!", "Успех", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadMealsFromDB();
				UpdateChart();
			}
		}
		else
		{
			MessageBox::Show("Выберите продукт", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}
	private: System::Void EditMeal(DataGridView^ table)
	{
		if (table->SelectedRows->Count == 1)
		{
			DataGridViewRow^ selectedRow = table->SelectedRows[0];

			int id = Convert::ToInt32(selectedRow->Cells[0]->Value);
			int weight = Convert::ToInt32(selectedRow->Cells[2]->Value);
			String^ name = selectedRow->Cells[1]->Value->ToString();
			double calories = Convert::ToDouble(selectedRow->Cells[3]->Value);
			double prot = Convert::ToDouble(selectedRow->Cells[4]->Value);
			double fats = Convert::ToDouble(selectedRow->Cells[5]->Value);
			double carbs = Convert::ToDouble(selectedRow->Cells[6]->Value);

			editForm = gcnew EditForm(id, name, prot, fats, carbs, calories, weight);
			editForm->ShowDialog();
			LoadMealsFromDB();
			UpdateChart();
		}
		else
		{
			MessageBox::Show("Выберите продукт из соответствующей таблицы!", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}
	private: System::Void DeleteMeal(DataGridView^ table)
	{
		if (table->SelectedRows->Count > 0)
		{
			int mealId = Convert::ToInt32(table->SelectedRows[0]->Cells[0]->Value);
			DatabaseManager::DeleteMeal(mealId);
			LoadMealsFromDB();
			MessageBox::Show("Прием пищи удален!", "Успех", MessageBoxButtons::OK, MessageBoxIcon::Information);
			UpdateChart();
		}
		else
		{
			MessageBox::Show("Выберите прием пищи для удаления", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}

	private: System::Void LoadMealsFromDB()
	{
		try
		{
			DataTable^ dtBreakfast = DatabaseManager::GetMealByDateAndType(1, dateTimePicker1->Value);
			dataGridViewBreakfast->DataSource = dtBreakfast;
			ApplyNewStyleToDataGridView(dataGridViewBreakfast);

			DataTable^ dtLunch = DatabaseManager::GetMealByDateAndType(2, dateTimePicker1->Value);
			dataGridViewLunch->DataSource = dtLunch;
			ApplyNewStyleToDataGridView(dataGridViewLunch);

			DataTable^ dtDinner = DatabaseManager::GetMealByDateAndType(3, dateTimePicker1->Value);
			dataGridViewDinner->DataSource = dtDinner;
			ApplyNewStyleToDataGridView(dataGridViewDinner);
		}
		catch (Exception^ ex)
		{
			MessageBox::Show("Ошибка загрузки данных: " + ex->Message);
		}
	}

	private: System::Boolean CheckDataGridViews()
	{
		return (dataGridViewBreakfast->RowCount != 0 || dataGridViewLunch->RowCount != 0 || dataGridViewDinner->RowCount != 0);
	}

	private: TotalFoodNutrients^ CountTotalNutrients()
	{
		int totalCalories = 0;
		double totalProteins = 0;
		double totalFats = 0;
		double totalCarbs = 0;

		if (dataGridViewBreakfast->RowCount != 0)
		{
			for (int i = 0; i < dataGridViewBreakfast->RowCount; i++)
			{
				totalCalories += Convert::ToInt32(dataGridViewBreakfast->Rows[i]->Cells[3]->Value);
				totalProteins += Convert::ToDouble(dataGridViewBreakfast->Rows[i]->Cells[4]->Value);
				totalFats += Convert::ToDouble(dataGridViewBreakfast->Rows[i]->Cells[5]->Value);
				totalCarbs += Convert::ToDouble(dataGridViewBreakfast->Rows[i]->Cells[6]->Value);
			}
		}
		if (dataGridViewLunch->RowCount != 0)
		{
			for (int i = 0; i < dataGridViewLunch->RowCount; i++)
			{
				totalCalories += Convert::ToInt32(dataGridViewLunch->Rows[i]->Cells[3]->Value);
				totalProteins += Convert::ToDouble(dataGridViewLunch->Rows[i]->Cells[4]->Value);
				totalFats += Convert::ToDouble(dataGridViewLunch->Rows[i]->Cells[5]->Value);
				totalCarbs += Convert::ToDouble(dataGridViewLunch->Rows[i]->Cells[6]->Value);
			}
		}
		if (dataGridViewDinner->RowCount != 0)
		{
			for (int i = 0; i < dataGridViewDinner->RowCount; i++)
			{
				totalCalories += Convert::ToInt32(dataGridViewDinner->Rows[i]->Cells[3]->Value);
				totalProteins += Convert::ToDouble(dataGridViewDinner->Rows[i]->Cells[4]->Value);
				totalFats += Convert::ToDouble(dataGridViewDinner->Rows[i]->Cells[5]->Value);
				totalCarbs += Convert::ToDouble(dataGridViewDinner->Rows[i]->Cells[6]->Value);
			}
		}

		return gcnew TotalFoodNutrients(totalCalories, totalProteins, totalFats, totalCarbs);
	}

	private: System::Void UpdateChart()
	{
		if (CheckDataGridViews())
		{
			TotalFoodNutrients^ ChartData = CountTotalNutrients();
			nutritionChart->Series->Clear();
			nutritionChart->Titles[0]->Text = String::Format("Всего калорий: {0:F0} ккал", ChartData->GetTotalCalories());

			Series^ series = gcnew Series("Калории");
			series->ChartType = SeriesChartType::Pie;
			series->ChartArea = "MainArea";
			series->IsValueShownAsLabel = false;
			series->Label = "#PERCENT{P1}";
			series->LabelForeColor = Color::White;
			series->Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
			series->LabelBackColor = Color::FromArgb(150, 0, 0, 0);

			AddDataPoint(series, "Белки", ChartData->GetTotalProteins(), Color::FromArgb(70, 130, 255));
			AddDataPoint(series, "Жиры", ChartData->GetTotalFats(), Color::FromArgb(255, 185, 70));
			AddDataPoint(series, "Углеводы", ChartData->GetTotalCarbs(), Color::FromArgb(130, 220, 100));

			HighlightLargestSegment(series);

			series->SetCustomProperty("PieLabelStyle", "Outside");
			series->SetCustomProperty("PieLineColor", "White");
			series->SetCustomProperty("PieLineWidth", "2");
			series->SetCustomProperty("PieStartAngle", "90");

			nutritionChart->Series->Add(series);
		}
		else
		{
			nutritionChart->Series->Clear();
			nutritionChart->Titles[0]->Text = "Всего калорий: 0 ккал";
		}
	}
	private: System::Void AddDataPoint(Series^ series, String^ name, Double value, Color color)
	{
		DataPoint^ point = gcnew DataPoint();
		Double nutrientCalories = (name == "Жиры") ? value * 9 : value * 4;

		point->SetValueXY(name, nutrientCalories);
		point->Color = color;
		point->LegendText = String::Format("{0}: {1:F1} г", name, value);
		point->ToolTip = String::Format("{0}: {1:F1} ккал", name, nutrientCalories);
		series->Points->Add(point);
	}
	private: System::Void HighlightLargestSegment(Series^ series)
	{
		if (series->Points->Count == 0) return;

		int maxIndex = 0;
		double maxValue = 0;

		for (int i = 0; i < series->Points->Count; i++)
		{
			if (series->Points[i]->YValues[0] > maxValue)
			{
				maxValue = series->Points[i]->YValues[0];
				maxIndex = i;
			}
		}
		series->Points[maxIndex]->SetCustomProperty("Exploded", "true");

		Color originalColor = series->Points[maxIndex]->Color;
		series->Points[maxIndex]->Color = Color::FromArgb(
			Math::Min(255, originalColor.R + 20),
			Math::Min(255, originalColor.G + 20),
			Math::Min(255, originalColor.B + 20)
		);
	}
	};
}
#endif