#pragma once

#ifndef MYFORM_H
#define MYFORM_H

#include "Data.h"
#include "BMIForm.h"
#include "DiaryForm.h"
#include "ProductForm.h"
#include "StatisticsForm.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace Zoje {

	/// <summary>
	/// Сводка для MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	private:
		bool dragging = false;
		Point dragCursorPoint;
		Point dragFormPoint;

	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: добавьте код конструктора
			//
			LoadIconsToBtns();
			if (!DatabaseManager::Initialize())
			{
				MessageBox::Show("Не удалось инициализировать базу данных. Приложение может работать некорректно.",
					"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btn_close;
	private: System::Windows::Forms::Button^ btn_show_bmi_clc;
	private: System::Windows::Forms::Button^ btn_show_diary;
	protected: System::Windows::Forms::Button^ btn_show_products;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Panel^ panel3;
	private: System::Windows::Forms::Label^ HomePageLabel;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Panel^ PanelDesktop;
	private: Form activeForm;
	protected: System::Windows::Forms::Button^ btn_show_statistics;
	private:

	private: System::Windows::Forms::Button^ btnMinimize;
	protected:

	private: 
	private: void LoadIconsToBtns() {
		btn_show_bmi_clc->Image = Image::FromFile("images\\calculator-3-24.png");
		btn_show_diary->Image = Image::FromFile("images\\calendar-24.png");
		btn_show_products->Image = Image::FromFile("images\\apple-3-24.png");
		btn_show_statistics->Image = Image::FromFile("images\\statistics-24.png");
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MyForm::typeid));
			this->btn_close = (gcnew System::Windows::Forms::Button());
			this->btn_show_bmi_clc = (gcnew System::Windows::Forms::Button());
			this->btn_show_diary = (gcnew System::Windows::Forms::Button());
			this->btn_show_products = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->btn_show_statistics = (gcnew System::Windows::Forms::Button());
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->panel3 = (gcnew System::Windows::Forms::Panel());
			this->btnMinimize = (gcnew System::Windows::Forms::Button());
			this->HomePageLabel = (gcnew System::Windows::Forms::Label());
			this->PanelDesktop = (gcnew System::Windows::Forms::Panel());
			this->panel1->SuspendLayout();
			this->panel2->SuspendLayout();
			this->panel3->SuspendLayout();
			this->SuspendLayout();
			// 
			// btn_close
			// 
			this->btn_close->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(6)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)));
			this->btn_close->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btn_close->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btn_close->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btn_close->Location = System::Drawing::Point(1082, 0);
			this->btn_close->Name = L"btn_close";
			this->btn_close->Size = System::Drawing::Size(31, 27);
			this->btn_close->TabIndex = 0;
			this->btn_close->Text = L"X";
			this->btn_close->UseVisualStyleBackColor = false;
			this->btn_close->Click += gcnew System::EventHandler(this, &MyForm::btn_close_Click);
			// 
			// btn_show_bmi_clc
			// 
			this->btn_show_bmi_clc->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			this->btn_show_bmi_clc->Dock = System::Windows::Forms::DockStyle::Top;
			this->btn_show_bmi_clc->FlatAppearance->BorderSize = 0;
			this->btn_show_bmi_clc->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btn_show_bmi_clc->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btn_show_bmi_clc->ForeColor = System::Drawing::Color::White;
			this->btn_show_bmi_clc->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_bmi_clc->Location = System::Drawing::Point(0, 90);
			this->btn_show_bmi_clc->Name = L"btn_show_bmi_clc";
			this->btn_show_bmi_clc->Size = System::Drawing::Size(180, 78);
			this->btn_show_bmi_clc->TabIndex = 2;
			this->btn_show_bmi_clc->Text = L"  Рассчет ИМТ";
			this->btn_show_bmi_clc->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_bmi_clc->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
			this->btn_show_bmi_clc->UseVisualStyleBackColor = false;
			this->btn_show_bmi_clc->Click += gcnew System::EventHandler(this, &MyForm::btn_show_bmi_clc_Click);
			// 
			// btn_show_diary
			// 
			this->btn_show_diary->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			this->btn_show_diary->Dock = System::Windows::Forms::DockStyle::Top;
			this->btn_show_diary->FlatAppearance->BorderSize = 0;
			this->btn_show_diary->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btn_show_diary->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btn_show_diary->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btn_show_diary->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_diary->Location = System::Drawing::Point(0, 168);
			this->btn_show_diary->Name = L"btn_show_diary";
			this->btn_show_diary->Size = System::Drawing::Size(180, 78);
			this->btn_show_diary->TabIndex = 3;
			this->btn_show_diary->Text = L"  Дневник                  питания";
			this->btn_show_diary->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_diary->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
			this->btn_show_diary->UseVisualStyleBackColor = false;
			this->btn_show_diary->Click += gcnew System::EventHandler(this, &MyForm::btn_show_diary_Click);
			// 
			// btn_show_products
			// 
			this->btn_show_products->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			this->btn_show_products->Dock = System::Windows::Forms::DockStyle::Top;
			this->btn_show_products->FlatAppearance->BorderSize = 0;
			this->btn_show_products->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btn_show_products->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btn_show_products->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btn_show_products->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_products->Location = System::Drawing::Point(0, 246);
			this->btn_show_products->Name = L"btn_show_products";
			this->btn_show_products->Size = System::Drawing::Size(180, 78);
			this->btn_show_products->TabIndex = 4;
			this->btn_show_products->Text = L"  База данных         продуктов";
			this->btn_show_products->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_products->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
			this->btn_show_products->UseVisualStyleBackColor = false;
			this->btn_show_products->Click += gcnew System::EventHandler(this, &MyForm::btn_show_products_Click);
			// 
			// panel1
			// 
			this->panel1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			this->panel1->Controls->Add(this->btn_show_statistics);
			this->panel1->Controls->Add(this->btn_show_products);
			this->panel1->Controls->Add(this->btn_show_diary);
			this->panel1->Controls->Add(this->btn_show_bmi_clc);
			this->panel1->Controls->Add(this->panel2);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Left;
			this->panel1->Location = System::Drawing::Point(0, 0);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(180, 681);
			this->panel1->TabIndex = 5;
			// 
			// btn_show_statistics
			// 
			this->btn_show_statistics->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(44)));
			this->btn_show_statistics->Dock = System::Windows::Forms::DockStyle::Top;
			this->btn_show_statistics->FlatAppearance->BorderSize = 0;
			this->btn_show_statistics->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btn_show_statistics->Font = (gcnew System::Drawing::Font(L"Arial", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btn_show_statistics->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btn_show_statistics->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_statistics->Location = System::Drawing::Point(0, 324);
			this->btn_show_statistics->Name = L"btn_show_statistics";
			this->btn_show_statistics->Size = System::Drawing::Size(180, 78);
			this->btn_show_statistics->TabIndex = 5;
			this->btn_show_statistics->Text = L"  Статистика";
			this->btn_show_statistics->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btn_show_statistics->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
			this->btn_show_statistics->UseVisualStyleBackColor = false;
			this->btn_show_statistics->Click += gcnew System::EventHandler(this, &MyForm::StatisticsBtn_Click);
			// 
			// panel2
			// 
			this->panel2->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(40)), static_cast<System::Int32>(static_cast<System::Byte>(24)),
				static_cast<System::Int32>(static_cast<System::Byte>(27)));
			this->panel2->Controls->Add(this->label2);
			this->panel2->Dock = System::Windows::Forms::DockStyle::Top;
			this->panel2->Location = System::Drawing::Point(0, 0);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(180, 90);
			this->panel2->TabIndex = 6;
			// 
			// label2
			// 
			this->label2->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			this->label2->Dock = System::Windows::Forms::DockStyle::Fill;
			this->label2->Font = (gcnew System::Drawing::Font(L"Arial", 14, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->ForeColor = System::Drawing::Color::White;
			this->label2->Location = System::Drawing::Point(0, 0);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(180, 90);
			this->label2->TabIndex = 0;
			this->label2->Text = L"Дневник питания";
			this->label2->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// panel3
			// 
			this->panel3->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(69)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
				static_cast<System::Int32>(static_cast<System::Byte>(40)));
			this->panel3->Controls->Add(this->btnMinimize);
			this->panel3->Controls->Add(this->btn_close);
			this->panel3->Controls->Add(this->HomePageLabel);
			this->panel3->Dock = System::Windows::Forms::DockStyle::Top;
			this->panel3->Location = System::Drawing::Point(180, 0);
			this->panel3->Name = L"panel3";
			this->panel3->Size = System::Drawing::Size(1113, 90);
			this->panel3->TabIndex = 6;
			// 
			// btnMinimize
			// 
			this->btnMinimize->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(6)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)));
			this->btnMinimize->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnMinimize->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnMinimize->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnMinimize->Location = System::Drawing::Point(1052, 0);
			this->btnMinimize->Name = L"btnMinimize";
			this->btnMinimize->Size = System::Drawing::Size(31, 27);
			this->btnMinimize->TabIndex = 1;
			this->btnMinimize->Text = L"__";
			this->btnMinimize->UseVisualStyleBackColor = false;
			this->btnMinimize->Click += gcnew System::EventHandler(this, &MyForm::btnMinimize_Click);
			// 
			// HomePageLabel
			// 
			this->HomePageLabel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->HomePageLabel->Dock = System::Windows::Forms::DockStyle::Fill;
			this->HomePageLabel->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->HomePageLabel->Font = (gcnew System::Drawing::Font(L"Arial", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->HomePageLabel->ForeColor = System::Drawing::Color::White;
			this->HomePageLabel->Location = System::Drawing::Point(0, 0);
			this->HomePageLabel->Name = L"HomePageLabel";
			this->HomePageLabel->Size = System::Drawing::Size(1113, 90);
			this->HomePageLabel->TabIndex = 0;
			this->HomePageLabel->Text = L"НАЧАЛЬНАЯ СТРАНИЦА";
			this->HomePageLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->HomePageLabel->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm::HomePageLabel_MouseDown);
			this->HomePageLabel->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm::HomePageLabel_MouseMove);
			this->HomePageLabel->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm::HomePageLabel_MouseUp);
			// 
			// PanelDesktop
			// 
			this->PanelDesktop->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->PanelDesktop->Dock = System::Windows::Forms::DockStyle::Fill;
			this->PanelDesktop->Location = System::Drawing::Point(180, 90);
			this->PanelDesktop->Name = L"PanelDesktop";
			this->PanelDesktop->Size = System::Drawing::Size(1113, 591);
			this->PanelDesktop->TabIndex = 7;
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::MistyRose;
			this->ClientSize = System::Drawing::Size(1293, 681);
			this->Controls->Add(this->PanelDesktop);
			this->Controls->Add(this->panel3);
			this->Controls->Add(this->panel1);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Margin = System::Windows::Forms::Padding(4, 3, 4, 3);
			this->Name = L"MyForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"DinnerDiary";
			this->panel1->ResumeLayout(false);
			this->panel2->ResumeLayout(false);
			this->panel3->ResumeLayout(false);
			this->ResumeLayout(false);

		}
#pragma endregion

	private: void OpenChildForm(Form^ ChildForm)
	{
		for each(Control ^ control in PanelDesktop->Controls)
		{
			if (control->GetType() == ChildForm->GetType())
			{
				control->BringToFront();
				return;
			}
		}
		PanelDesktop->Controls->Clear();
		ChildForm->TopLevel = false;
		ChildForm->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
		ChildForm->Dock = System::Windows::Forms::DockStyle::Fill;

		this->PanelDesktop->Controls->Add(ChildForm);
		ChildForm->Show();
	}
	private: void LabelTextCorrection(Label^ label, String^ line)
	{
		label->Text = line;
	}

	private: System::Void btn_close_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		Application::Exit();
	}
	private: System::Void btn_show_bmi_clc_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		OpenChildForm(gcnew BMIForm());
		LabelTextCorrection(HomePageLabel, "РАССЧЕТ ИНДЕКСА МАССЫ ТЕЛА");
	}
	private: System::Void btn_show_diary_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		OpenChildForm(gcnew DiaryForm());
		LabelTextCorrection(HomePageLabel, "ДНЕВНИК ПИТАНИЯ");
	}
	private: System::Void btn_show_products_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		OpenChildForm(gcnew ProductForm());
		LabelTextCorrection(HomePageLabel, "ПРОДУКТЫ");
	}
	private: System::Void StatisticsBtn_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		OpenChildForm(gcnew StatisticsForm());
		LabelTextCorrection(HomePageLabel, "СТАТИСТИКА");
	}

	private: System::Void btnMinimize_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		this->WindowState = FormWindowState::Minimized;
	}

	private: System::Void HomePageLabel_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) 
	{
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			dragging = true;
			dragCursorPoint = Cursor->Position;
			dragFormPoint = this->Location;
		}
	}
	private: System::Void HomePageLabel_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) 
	{
		if (dragging)
		{
			Point difference = Point::Subtract(Cursor->Position, System::Drawing::Size(dragCursorPoint));
			this->Location = Point::Add(dragFormPoint, System::Drawing::Size(difference));
		}
	}
	private: System::Void HomePageLabel_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			dragging = false;
		}
	}

};
}
#endif // !1