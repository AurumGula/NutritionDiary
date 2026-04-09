#pragma once

#ifndef PRODUCTFORM_H
#define PRODUCTFORM_H

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::IO;
using namespace System::Data::OleDb;

namespace Zoje 
{
	
	/// <summary>
	/// Сводка для ProductForm
	/// </summary>
	public ref class ProductForm : public System::Windows::Forms::Form
	{
	public:
		ProductForm(void)
		{
			InitializeComponent();
			//
			//TODO: добавьте код конструктора
			//
			LoadFromDB();
			ApplyNewStyleToDataGridView();
		}
	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~ProductForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ ProductGridView;
	protected:
	private: System::Windows::Forms::Button^ AddBtn;
	private: System::Windows::Forms::Button^ DeleteBtn;
	internal: System::Windows::Forms::Button^ EditBtn;
	private: System::Windows::Forms::TextBox^ ProductNameTextBox;
	private: System::Windows::Forms::TextBox^ ProteinsTextBox;
	private: System::Windows::Forms::TextBox^ FatsTextBox;
	private: System::Windows::Forms::TextBox^ CaloriesTextBox;
	private: System::Windows::Forms::Label ^label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::TextBox^ CarbsTextBox;
	private: System::Windows::Forms::Panel^ LabalPanel;
	private: System::Windows::Forms::Panel^ TexBoxPanel;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Panel^ AddPanel1;
	internal: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ IDcolumn;
	   internal:
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ NameP;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Proteins;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Fats;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Carbs;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Calories;

	private:
		void ApplyNewStyleToDataGridView()
		{
			ProductGridView->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			ProductGridView->ReadOnly = true;
			ProductGridView->AllowUserToAddRows = false;
			ProductGridView->AllowUserToDeleteRows = false;
			ProductGridView->BackgroundColor = System::Drawing::Color::White;
			ProductGridView->BorderStyle = System::Windows::Forms::BorderStyle::None;
			ProductGridView->RowHeadersVisible = false;
			ProductGridView->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
			ProductGridView->RowTemplate->Height = 38;
			ProductGridView->ColumnHeadersHeight = 50;
			ProductGridView->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			ProductGridView->AllowUserToResizeColumns = false;
			ProductGridView->AllowUserToResizeRows = false;

			ProductGridView->EnableHeadersVisualStyles = false;

			ProductGridView->ColumnHeadersDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(106, 43, 61);
			ProductGridView->ColumnHeadersDefaultCellStyle->ForeColor = System::Drawing::Color::White;
			ProductGridView->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold);
			ProductGridView->ColumnHeadersDefaultCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleCenter;
			ProductGridView->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::Single;
			ProductGridView->ColumnHeadersDefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(106, 43, 61);

			ProductGridView->DefaultCellStyle->BackColor = System::Drawing::Color::White;
			ProductGridView->DefaultCellStyle->ForeColor = System::Drawing::Color::FromArgb(64, 64, 64);
			ProductGridView->DefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(206, 113, 113);
			ProductGridView->DefaultCellStyle->SelectionForeColor = System::Drawing::Color::White;
			ProductGridView->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
			ProductGridView->DefaultCellStyle->Padding = System::Windows::Forms::Padding(5);
			ProductGridView->DefaultCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;

			ProductGridView->AlternatingRowsDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(248, 248, 248);

			ProductGridView->RowsDefaultCellStyle->BackColor = System::Drawing::Color::White;
			ProductGridView->RowsDefaultCellStyle->ForeColor = System::Drawing::Color::FromArgb(64, 64, 64);
			ProductGridView->RowsDefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(206, 113, 113);
			ProductGridView->RowsDefaultCellStyle->SelectionForeColor = System::Drawing::Color::White;

			ProductGridView->GridColor = System::Drawing::Color::FromArgb(230, 230, 230);
			ProductGridView->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;

			ProductGridView->RowHeadersDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(66, 25, 44);
			ProductGridView->RowHeadersDefaultCellStyle->ForeColor = System::Drawing::Color::White;

			ProductGridView->Columns->Clear();

			IDcolumn = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			IDcolumn->DataPropertyName = L"ProductID";
			IDcolumn->HeaderText = L"ID";
			IDcolumn->Name = L"IDcolumn";
			IDcolumn->ReadOnly = true;
			IDcolumn->Width = 45;
			IDcolumn->DefaultCellStyle->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleCenter;
			IDcolumn->Visible = false;

			NameP = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			NameP->DataPropertyName = L"ProductName";
			NameP->HeaderText = L"Название";
			NameP->Name = L"NameP";
			NameP->ReadOnly = true;

			Proteins = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			Proteins->DataPropertyName = L"Proteins";
			Proteins->HeaderText = L"Белки (г)";
			Proteins->Name = L"Proteins";
			Proteins->ReadOnly = true;
			Proteins->DefaultCellStyle->Format = L"N1";

			Fats = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			Fats->DataPropertyName = L"Fats";
			Fats->HeaderText = L"Жиры (г)";
			Fats->Name = L"Fats";
			Fats->ReadOnly = true;
			Fats->DefaultCellStyle->Format = L"N1";

			Carbs = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			Carbs->DataPropertyName = L"Carbohydrates";
			Carbs->HeaderText = L"Углеводы (г)";
			Carbs->Name = L"Carbs";
			Carbs->ReadOnly = true;
			Carbs->DefaultCellStyle->Format = L"N1";

			Calories = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			Calories->DataPropertyName = L"Calories";
			Calories->HeaderText = L"Калории (на 100 г)";
			Calories->Name = L"Calories";
			Calories->ReadOnly = true;
			Calories->DefaultCellStyle->Format = L"N1";

			ProductGridView->Columns->AddRange(gcnew cli::array<System::Windows::Forms::DataGridViewColumn^>(6) {
				IDcolumn, NameP, Proteins, Fats, Carbs, Calories
			});

			IDcolumn->Width = 45;
			NameP->Width = 160;
			Proteins->Width = 90;
			Fats->Width = 90;
			Carbs->Width = 100;
			Calories->Width = 110;
		}



		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle2 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle9 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle10 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle11 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle3 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle4 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle5 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle6 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle7 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle8 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->ProductGridView = (gcnew System::Windows::Forms::DataGridView());
			this->AddBtn = (gcnew System::Windows::Forms::Button());
			this->DeleteBtn = (gcnew System::Windows::Forms::Button());
			this->EditBtn = (gcnew System::Windows::Forms::Button());
			this->ProductNameTextBox = (gcnew System::Windows::Forms::TextBox());
			this->ProteinsTextBox = (gcnew System::Windows::Forms::TextBox());
			this->FatsTextBox = (gcnew System::Windows::Forms::TextBox());
			this->CaloriesTextBox = (gcnew System::Windows::Forms::TextBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->CarbsTextBox = (gcnew System::Windows::Forms::TextBox());
			this->LabalPanel = (gcnew System::Windows::Forms::Panel());
			this->TexBoxPanel = (gcnew System::Windows::Forms::Panel());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->AddPanel1 = (gcnew System::Windows::Forms::Panel());
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->IDcolumn = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->NameP = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Proteins = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Fats = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Carbs = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Calories = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->ProductGridView))->BeginInit();
			this->LabalPanel->SuspendLayout();
			this->TexBoxPanel->SuspendLayout();
			this->panel1->SuspendLayout();
			this->AddPanel1->SuspendLayout();
			this->panel2->SuspendLayout();
			this->SuspendLayout();
			//
			// ProductGridView
			//
			this->ProductGridView->AllowUserToAddRows = false;
			this->ProductGridView->AllowUserToDeleteRows = false;
			this->ProductGridView->BackgroundColor = System::Drawing::Color::White;
			this->ProductGridView->Location = System::Drawing::Point(474, 34);
			this->ProductGridView->Name = L"ProductGridView";
			this->ProductGridView->Size = System::Drawing::Size(573, 431);
			this->ProductGridView->TabIndex = 5;
			this->ProductGridView->ReadOnly = true;
			this->ProductGridView->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &ProductForm::ProductGridView_CellClick);
			// 
			// AddBtn
			// 
			this->AddBtn->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->AddBtn->FlatAppearance->BorderSize = 0;
			this->AddBtn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->AddBtn->Font = (gcnew System::Drawing::Font(L"Arial", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->AddBtn->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->AddBtn->Location = System::Drawing::Point(474, 501);
			this->AddBtn->Name = L"AddBtn";
			this->AddBtn->Size = System::Drawing::Size(122, 53);
			this->AddBtn->TabIndex = 6;
			this->AddBtn->Text = L"Добавить";
			this->AddBtn->UseVisualStyleBackColor = false;
			this->AddBtn->Click += gcnew System::EventHandler(this, &ProductForm::AddBtn_Click);
			// 
			// DeleteBtn
			// 
			this->DeleteBtn->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->DeleteBtn->FlatAppearance->BorderSize = 0;
			this->DeleteBtn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->DeleteBtn->Font = (gcnew System::Drawing::Font(L"Arial", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->DeleteBtn->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->DeleteBtn->Location = System::Drawing::Point(774, 501);
			this->DeleteBtn->Name = L"DeleteBtn";
			this->DeleteBtn->Size = System::Drawing::Size(122, 53);
			this->DeleteBtn->TabIndex = 7;
			this->DeleteBtn->Text = L"Удалить";
			this->DeleteBtn->UseVisualStyleBackColor = false;
			this->DeleteBtn->Click += gcnew System::EventHandler(this, &ProductForm::DeleteBtn_Click);
			// 
			// EditBtn
			// 
			this->EditBtn->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->EditBtn->FlatAppearance->BorderSize = 0;
			this->EditBtn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->EditBtn->Font = (gcnew System::Drawing::Font(L"Arial", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->EditBtn->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->EditBtn->Location = System::Drawing::Point(623, 501);
			this->EditBtn->Name = L"EditBtn";
			this->EditBtn->Size = System::Drawing::Size(122, 53);
			this->EditBtn->TabIndex = 8;
			this->EditBtn->Text = L"Изменить";
			this->EditBtn->UseVisualStyleBackColor = false;
			this->EditBtn->Click += gcnew System::EventHandler(this, &ProductForm::EditBtn_Click);
			// 
			// ProductNameTextBox
			// 
			this->ProductNameTextBox->BackColor = System::Drawing::Color::White;
			this->ProductNameTextBox->Dock = System::Windows::Forms::DockStyle::Top;
			this->ProductNameTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->ProductNameTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->ProductNameTextBox->Location = System::Drawing::Point(0, 0);
			this->ProductNameTextBox->MaxLength = 20;
			this->ProductNameTextBox->Multiline = true;
			this->ProductNameTextBox->Name = L"ProductNameTextBox";
			this->ProductNameTextBox->Size = System::Drawing::Size(187, 33);
			this->ProductNameTextBox->TabIndex = 9;
			// 
			// ProteinsTextBox
			// 
			this->ProteinsTextBox->BackColor = System::Drawing::Color::White;
			this->ProteinsTextBox->Dock = System::Windows::Forms::DockStyle::Top;
			this->ProteinsTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->ProteinsTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->ProteinsTextBox->Location = System::Drawing::Point(0, 33);
			this->ProteinsTextBox->MaxLength = 3;
			this->ProteinsTextBox->Multiline = true;
			this->ProteinsTextBox->Name = L"ProteinsTextBox";
			this->ProteinsTextBox->Size = System::Drawing::Size(187, 33);
			this->ProteinsTextBox->TabIndex = 10;
			this->ProteinsTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &ProductForm::ProteinsTextBox_KeyPress);
			// 
			// FatsTextBox
			// 
			this->FatsTextBox->BackColor = System::Drawing::Color::White;
			this->FatsTextBox->Dock = System::Windows::Forms::DockStyle::Top;
			this->FatsTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->FatsTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->FatsTextBox->Location = System::Drawing::Point(0, 66);
			this->FatsTextBox->MaxLength = 3;
			this->FatsTextBox->Multiline = true;
			this->FatsTextBox->Name = L"FatsTextBox";
			this->FatsTextBox->Size = System::Drawing::Size(187, 33);
			this->FatsTextBox->TabIndex = 11;
			this->FatsTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &ProductForm::FatsTextBox_KeyPress);
			// 
			// CaloriesTextBox
			// 
			this->CaloriesTextBox->BackColor = System::Drawing::Color::White;
			this->CaloriesTextBox->Dock = System::Windows::Forms::DockStyle::Top;
			this->CaloriesTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->CaloriesTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->CaloriesTextBox->Location = System::Drawing::Point(0, 132);
			this->CaloriesTextBox->MaxLength = 3;
			this->CaloriesTextBox->Multiline = true;
			this->CaloriesTextBox->Name = L"CaloriesTextBox";
			this->CaloriesTextBox->Size = System::Drawing::Size(187, 33);
			this->CaloriesTextBox->TabIndex = 12;
			this->CaloriesTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &ProductForm::CaloriesTextBox_KeyPress);
			// 
			// label1
			// 
			this->label1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->label1->Dock = System::Windows::Forms::DockStyle::Top;
			this->label1->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label1->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label1->Location = System::Drawing::Point(0, 0);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(223, 33);
			this->label1->TabIndex = 13;
			this->label1->Text = L"Название продукта";
			this->label1->TextAlign = System::Drawing::ContentAlignment::BottomLeft;
			// 
			// label2
			// 
			this->label2->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->label2->Dock = System::Windows::Forms::DockStyle::Top;
			this->label2->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label2->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label2->Location = System::Drawing::Point(0, 33);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(223, 33);
			this->label2->TabIndex = 14;
			this->label2->Text = L"Белки (грамм)";
			this->label2->TextAlign = System::Drawing::ContentAlignment::BottomLeft;
			// 
			// label3
			// 
			this->label3->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->label3->Dock = System::Windows::Forms::DockStyle::Top;
			this->label3->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label3->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label3->Location = System::Drawing::Point(0, 66);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(223, 33);
			this->label3->TabIndex = 15;
			this->label3->Text = L"Жиры (грамм)";
			this->label3->TextAlign = System::Drawing::ContentAlignment::BottomLeft;
			// 
			// label4
			// 
			this->label4->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->label4->Dock = System::Windows::Forms::DockStyle::Top;
			this->label4->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label4->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label4->Location = System::Drawing::Point(0, 99);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(223, 33);
			this->label4->TabIndex = 16;
			this->label4->Text = L"Углеводы (грамм)";
			this->label4->TextAlign = System::Drawing::ContentAlignment::BottomLeft;
			// 
			// label5
			// 
			this->label5->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->label5->Dock = System::Windows::Forms::DockStyle::Top;
			this->label5->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label5->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label5->Location = System::Drawing::Point(0, 132);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(223, 33);
			this->label5->TabIndex = 17;
			this->label5->Text = L"Калории (не обязательно)";
			this->label5->TextAlign = System::Drawing::ContentAlignment::BottomLeft;
			// 
			// CarbsTextBox
			// 
			this->CarbsTextBox->BackColor = System::Drawing::Color::White;
			this->CarbsTextBox->Dock = System::Windows::Forms::DockStyle::Top;
			this->CarbsTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->CarbsTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->CarbsTextBox->Location = System::Drawing::Point(0, 99);
			this->CarbsTextBox->MaxLength = 3;
			this->CarbsTextBox->Multiline = true;
			this->CarbsTextBox->Name = L"CarbsTextBox";
			this->CarbsTextBox->Size = System::Drawing::Size(187, 33);
			this->CarbsTextBox->TabIndex = 18;
			this->CarbsTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &ProductForm::CarbsTextBox_KeyPress);
			// 
			// LabalPanel
			// 
			this->LabalPanel->Controls->Add(this->label5);
			this->LabalPanel->Controls->Add(this->label4);
			this->LabalPanel->Controls->Add(this->label3);
			this->LabalPanel->Controls->Add(this->label2);
			this->LabalPanel->Controls->Add(this->label1);
			this->LabalPanel->Dock = System::Windows::Forms::DockStyle::Left;
			this->LabalPanel->Location = System::Drawing::Point(0, 0);
			this->LabalPanel->Name = L"LabalPanel";
			this->LabalPanel->Size = System::Drawing::Size(223, 168);
			this->LabalPanel->TabIndex = 19;
			// 
			// TexBoxPanel
			// 
			this->TexBoxPanel->Controls->Add(this->CaloriesTextBox);
			this->TexBoxPanel->Controls->Add(this->CarbsTextBox);
			this->TexBoxPanel->Controls->Add(this->FatsTextBox);
			this->TexBoxPanel->Controls->Add(this->ProteinsTextBox);
			this->TexBoxPanel->Controls->Add(this->ProductNameTextBox);
			this->TexBoxPanel->Dock = System::Windows::Forms::DockStyle::Right;
			this->TexBoxPanel->Location = System::Drawing::Point(220, 0);
			this->TexBoxPanel->Name = L"TexBoxPanel";
			this->TexBoxPanel->Size = System::Drawing::Size(187, 168);
			this->TexBoxPanel->TabIndex = 20;
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->AddPanel1);
			this->panel1->Controls->Add(this->panel2);
			this->panel1->Location = System::Drawing::Point(42, 34);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(407, 207);
			this->panel1->TabIndex = 21;
			// 
			// AddPanel1
			// 
			this->AddPanel1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->AddPanel1->Controls->Add(this->LabalPanel);
			this->AddPanel1->Controls->Add(this->TexBoxPanel);
			this->AddPanel1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->AddPanel1->Location = System::Drawing::Point(0, 39);
			this->AddPanel1->Name = L"AddPanel1";
			this->AddPanel1->Size = System::Drawing::Size(407, 168);
			this->AddPanel1->TabIndex = 22;
			// 
			// panel2
			// 
			this->panel2->Controls->Add(this->label6);
			this->panel2->Dock = System::Windows::Forms::DockStyle::Top;
			this->panel2->Location = System::Drawing::Point(0, 0);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(407, 39);
			this->panel2->TabIndex = 0;
			// 
			// label6
			// 
			this->label6->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->label6->Dock = System::Windows::Forms::DockStyle::Top;
			this->label6->Font = (gcnew System::Drawing::Font(L"Arial Narrow", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label6->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->label6->Location = System::Drawing::Point(0, 0);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(407, 39);
			this->label6->TabIndex = 0;
			this->label6->Text = L"Добавить продукт (на 100 грамм)";
			// 
			// button1
			// 
			this->button1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->button1->FlatAppearance->BorderSize = 0;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->button1->Font = (gcnew System::Drawing::Font(L"Arial", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->button1->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->button1->Location = System::Drawing::Point(925, 501);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(122, 53);
			this->button1->TabIndex = 22;
			this->button1->Text = L"Обновить";
			this->button1->UseVisualStyleBackColor = false;
			this->button1->Click += gcnew System::EventHandler(this, &ProductForm::btn_update_Click);
			// 
			// IDcolumn
			// 
			this->IDcolumn->DataPropertyName = L"ProductID";
			dataGridViewCellStyle3->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			dataGridViewCellStyle3->ForeColor = System::Drawing::Color::White;
			dataGridViewCellStyle3->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle3->SelectionForeColor = System::Drawing::Color::White;
			this->IDcolumn->DefaultCellStyle = dataGridViewCellStyle3;
			this->IDcolumn->HeaderText = L"ID";
			this->IDcolumn->Name = L"IDcolumn";
			this->IDcolumn->ReadOnly = true;
			this->IDcolumn->Resizable = System::Windows::Forms::DataGridViewTriState::False;
			this->IDcolumn->Width = 30;
			// 
			// NameP
			// 
			this->NameP->DataPropertyName = L"ProductName";
			dataGridViewCellStyle4->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle4->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			dataGridViewCellStyle4->ForeColor = System::Drawing::Color::White;
			dataGridViewCellStyle4->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle4->SelectionForeColor = System::Drawing::Color::White;
			this->NameP->DefaultCellStyle = dataGridViewCellStyle4;
			this->NameP->HeaderText = L"Название";
			this->NameP->Name = L"NameP";
			this->NameP->ReadOnly = true;
			// 
			// Proteins
			// 
			this->Proteins->DataPropertyName = L"Proteins";
			dataGridViewCellStyle5->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle5->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			dataGridViewCellStyle5->ForeColor = System::Drawing::Color::White;
			dataGridViewCellStyle5->Format = L"N1";
			dataGridViewCellStyle5->NullValue = nullptr;
			dataGridViewCellStyle5->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle5->SelectionForeColor = System::Drawing::Color::White;
			this->Proteins->DefaultCellStyle = dataGridViewCellStyle5;
			this->Proteins->HeaderText = L"Белки (г)";
			this->Proteins->Name = L"Proteins";
			this->Proteins->ReadOnly = true;
			// 
			// Fats
			// 
			this->Fats->DataPropertyName = L"Fats";
			dataGridViewCellStyle6->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle6->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			dataGridViewCellStyle6->ForeColor = System::Drawing::Color::White;
			dataGridViewCellStyle6->Format = L"N1";
			dataGridViewCellStyle6->NullValue = nullptr;
			dataGridViewCellStyle6->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle6->SelectionForeColor = System::Drawing::Color::White;
			this->Fats->DefaultCellStyle = dataGridViewCellStyle6;
			this->Fats->HeaderText = L"Жиры (г)";
			this->Fats->Name = L"Fats";
			this->Fats->ReadOnly = true;
			// 
			// Carbs
			// 
			this->Carbs->DataPropertyName = L"Carbohydrates";
			dataGridViewCellStyle7->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle7->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			dataGridViewCellStyle7->ForeColor = System::Drawing::Color::White;
			dataGridViewCellStyle7->Format = L"N1";
			dataGridViewCellStyle7->NullValue = nullptr;
			dataGridViewCellStyle7->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle7->SelectionForeColor = System::Drawing::Color::White;
			this->Carbs->DefaultCellStyle = dataGridViewCellStyle7;
			this->Carbs->HeaderText = L"Углеводы (г)";
			this->Carbs->Name = L"Carbs";
			this->Carbs->ReadOnly = true;
			// 
			// Calories
			// 
			this->Calories->DataPropertyName = L"Calories";
			dataGridViewCellStyle8->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle8->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			dataGridViewCellStyle8->ForeColor = System::Drawing::Color::White;
			dataGridViewCellStyle8->Format = L"N1";
			dataGridViewCellStyle8->NullValue = nullptr;
			dataGridViewCellStyle8->SelectionBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			dataGridViewCellStyle8->SelectionForeColor = System::Drawing::Color::White;
			this->Calories->DefaultCellStyle = dataGridViewCellStyle8;
			this->Calories->HeaderText = L"Калории (на 100 г)";
			this->Calories->Name = L"Calories";
			this->Calories->ReadOnly = true;
			// 
			// ProductForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->ClientSize = System::Drawing::Size(1114, 591);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->EditBtn);
			this->Controls->Add(this->DeleteBtn);
			this->Controls->Add(this->AddBtn);
			this->Controls->Add(this->ProductGridView);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Name = L"ProductForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Load += gcnew System::EventHandler(this, &ProductForm::ProductForm_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->ProductGridView))->EndInit();
			this->LabalPanel->ResumeLayout(false);
			this->TexBoxPanel->ResumeLayout(false);
			this->TexBoxPanel->PerformLayout();
			this->panel1->ResumeLayout(false);
			this->AddPanel1->ResumeLayout(false);
			this->panel2->ResumeLayout(false);
			this->ResumeLayout(false);

		}
#pragma endregion
	private: Void LoadFromDB()
		{
			try
			{
				DataTable^ dt = DatabaseManager::GetAllProducts();
				ProductGridView->AutoGenerateColumns = false;
				ProductGridView->DataSource = dt;
			}
			catch (Exception^ ex)
			{
				MessageBox::Show("Ошибка загрузки данных: " + ex->Message);
			}
		}

	private: bool CheckNutrientsCalories(double calories, double proteins, double fats, double carbs) 
	{
		if (calories >= proteins * 4 + fats * 9 + carbs * 4)
		{
			return true;
		}
		return false;
	}

	private: void MaskForTxtbIsDigit(System::Windows::Forms::KeyPressEventArgs^ letter)
		{
			if (!Char::IsDigit(letter->KeyChar) && !Char::IsControl(letter->KeyChar) && letter->KeyChar != ',')
			{
				letter->Handled = true;
			}
			if (letter->KeyChar == '\r')
			{
				letter->Handled = true;
			}
		}

	private: System::Void btn_close_Click(System::Object^ sender, System::EventArgs^ e)
	{
		Application::Exit();
	}
	private: System::Void btn_back_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->Hide();
	}

	private: System::Void ProductForm_Load(System::Object^ sender, System::EventArgs^ e)
	{
		LoadFromDB();
	}

	private: System::Void AddBtn_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (String::IsNullOrEmpty(ProductNameTextBox->Text) ||
			String::IsNullOrEmpty(ProteinsTextBox->Text) ||
			String::IsNullOrEmpty(FatsTextBox->Text) ||
			String::IsNullOrEmpty(CarbsTextBox->Text))
		{
			MessageBox::Show("Все поля кроме калорий должны быть заполнены!", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		else
		{
			try
			{
				double proteins, fats, carbs, calories;
				Double::TryParse(ProteinsTextBox->Text, proteins);
				Double::TryParse(FatsTextBox->Text, fats);
				Double::TryParse(CarbsTextBox->Text, carbs);

				if (String::IsNullOrEmpty(CaloriesTextBox->Text))
				{
					calories = proteins * 4 + fats * 9 + carbs * 4;
				}
				else
				{
					Double::TryParse(CaloriesTextBox->Text, calories);
				}

				if (!CheckNutrientsCalories(calories, proteins, fats, carbs))
				{
					MessageBox::Show("Сумма калорий нутриентов не должна быть меньше указаных калорий", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
					return;
				}

				if (DatabaseManager::AddProduct(ProductNameTextBox->Text, proteins, fats, carbs, calories))
				{
					MessageBox::Show("Продукт добавлен в базу данных!", "Информация", MessageBoxButtons::OK, MessageBoxIcon::Information);

					ProductNameTextBox->Clear();
					ProteinsTextBox->Clear();
					FatsTextBox->Clear();
					CarbsTextBox->Clear();
					CaloriesTextBox->Clear();

					LoadFromDB();
				}
			}
			catch (Exception^ ex)
			{
				MessageBox::Show("Ошибка добавления: " + ex->Message, "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	}
	private: System::Void DeleteBtn_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (ProductGridView->SelectedRows->Count == 0)
		{
			MessageBox::Show("Выберите строку из таблицы, чтобы удалить!", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		try
		{
			int productId = Convert::ToInt32(ProductGridView->SelectedRows[0]->Cells[0]->Value);

			if (MessageBox::Show("Вы уверены, что хотите удалить этот продукт?", "Подтверждение",
				MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
			{
				if (DatabaseManager::DeleteProduct(productId))
				{
					MessageBox::Show("Продукт удален из базы данных!", "Информация", MessageBoxButtons::OK, MessageBoxIcon::Information);

					ProductNameTextBox->Clear();
					ProteinsTextBox->Clear();
					FatsTextBox->Clear();
					CarbsTextBox->Clear();
					CaloriesTextBox->Clear();

					LoadFromDB();
				}
			}
		}
		catch (Exception^ ex)
		{
			MessageBox::Show("Ошибка удаления: " + ex->Message);
		}
	}
	private: System::Void EditBtn_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (String::IsNullOrEmpty(ProductNameTextBox->Text) ||
			String::IsNullOrEmpty(ProteinsTextBox->Text) ||
			String::IsNullOrEmpty(FatsTextBox->Text) ||
			String::IsNullOrEmpty(CarbsTextBox->Text) ||
			ProductGridView->SelectedRows->Count == 0)
		{
			MessageBox::Show("Выберите строку из таблицы и заполните все значения кроме калорий!", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		else
		{
			try
			{
				int productId = Convert::ToInt32(ProductGridView->SelectedRows[0]->Cells[0]->Value);
				double proteins, fats, carbs, calories;

				Double::TryParse(ProteinsTextBox->Text, proteins);
				Double::TryParse(FatsTextBox->Text, fats);
				Double::TryParse(CarbsTextBox->Text, carbs);

				if (String::IsNullOrEmpty(CaloriesTextBox->Text))
				{
					calories = proteins * 4 + fats * 9 + carbs * 4;
				}
				else
				{
					Double::TryParse(CaloriesTextBox->Text, calories);
				}

				if (!CheckNutrientsCalories(calories, proteins, fats, carbs))
				{
					MessageBox::Show("Сумма калорий нутриентов не должна быть меньше указаных калорий", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
					return;
				}

				if (DatabaseManager::UpdateProduct(productId, ProductNameTextBox->Text, proteins, fats, carbs, calories))
				{
					MessageBox::Show("Продукт обновлен в базе данных!", "Информация", MessageBoxButtons::OK, MessageBoxIcon::Information);

					ProductNameTextBox->Clear();
					ProteinsTextBox->Clear();
					FatsTextBox->Clear();
					CarbsTextBox->Clear();
					CaloriesTextBox->Clear();

					LoadFromDB();
				}
			}
			catch (Exception^ ex)
			{
				MessageBox::Show("Ошибка обновления: " + ex->Message);
			}
		}
	}

	private: System::Void ProteinsTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		MaskForTxtbIsDigit(e);
	}
	private: System::Void FatsTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		MaskForTxtbIsDigit(e);
	}
	private: System::Void CarbsTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		MaskForTxtbIsDigit(e);
	}
	private: System::Void CaloriesTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		MaskForTxtbIsDigit(e);
	}

	private: System::Void ProductGridView_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
	{
		if (e->RowIndex >= 0)
		{
			ProductNameTextBox->Text = ProductGridView->Rows[e->RowIndex]->Cells[1]->Value->ToString();
			ProteinsTextBox->Text = ProductGridView->Rows[e->RowIndex]->Cells[2]->Value->ToString();
			FatsTextBox->Text = ProductGridView->Rows[e->RowIndex]->Cells[3]->Value->ToString();
			CarbsTextBox->Text = ProductGridView->Rows[e->RowIndex]->Cells[4]->Value->ToString();
			CaloriesTextBox->Text = ProductGridView->Rows[e->RowIndex]->Cells[5]->Value->ToString();
		}
	}
	private: System::Void btn_update_Click(System::Object^ sender, System::EventArgs^ e)
	{
		LoadFromDB();
		MessageBox::Show("Данные обновлены!", "Информация", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}

};
}
#endif
