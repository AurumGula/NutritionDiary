#pragma once

#ifndef EDITFORM_H
#define EDITFORM_H

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace Zoje {

	/// <summary>
	/// Сводка для EditForm
	/// </summary>
	public ref class EditForm : public System::Windows::Forms::Form
	{
	private:
		bool dragging = false;
		Point dragCursorPoint;
		Point dragFormPoint;
		Product ^product;

	public:
		EditForm(int id, String^ name, Double proteins, Double fats, Double carbohydrates, Double calories, int weight)
		{
			InitializeComponent();
			IniTxtBoxes(name, proteins, fats, carbohydrates, calories, weight);
			IniProduct(id, name, proteins, fats, carbohydrates, calories, weight);
			//
			//TODO: добавьте код конструктора
			//
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~EditForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btn_close;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Panel^ panel9;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Panel^ panel12;
	private: System::Windows::Forms::TextBox^ txtWeight;
	private: System::Windows::Forms::TextBox^ txtCalories;
	private: System::Windows::Forms::TextBox^ txtCarbs;
	private: System::Windows::Forms::TextBox^ txtFats;
	private: System::Windows::Forms::TextBox^ txtProteins;
	private: System::Windows::Forms::TextBox^ txtProductName;
	internal: System::Windows::Forms::Button^ EditBtn;
	private:


	protected:

	private:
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
			this->btn_close = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->EditBtn = (gcnew System::Windows::Forms::Button());
			this->panel9 = (gcnew System::Windows::Forms::Panel());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->panel12 = (gcnew System::Windows::Forms::Panel());
			this->txtWeight = (gcnew System::Windows::Forms::TextBox());
			this->txtCalories = (gcnew System::Windows::Forms::TextBox());
			this->txtCarbs = (gcnew System::Windows::Forms::TextBox());
			this->txtFats = (gcnew System::Windows::Forms::TextBox());
			this->txtProteins = (gcnew System::Windows::Forms::TextBox());
			this->txtProductName = (gcnew System::Windows::Forms::TextBox());
			this->panel1->SuspendLayout();
			this->panel2->SuspendLayout();
			this->panel9->SuspendLayout();
			this->panel12->SuspendLayout();
			this->SuspendLayout();
			// 
			// btn_close
			// 
			this->btn_close->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(6)),
				static_cast<System::Int32>(static_cast<System::Byte>(25)));
			this->btn_close->Dock = System::Windows::Forms::DockStyle::Right;
			this->btn_close->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btn_close->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btn_close->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btn_close->Location = System::Drawing::Point(355, 0);
			this->btn_close->Name = L"btn_close";
			this->btn_close->Size = System::Drawing::Size(36, 36);
			this->btn_close->TabIndex = 1;
			this->btn_close->Text = L"X";
			this->btn_close->UseVisualStyleBackColor = false;
			this->btn_close->Click += gcnew System::EventHandler(this, &EditForm::btn_close_Click);
			// 
			// panel1
			// 
			this->panel1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->panel1->Controls->Add(this->btn_close);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Top;
			this->panel1->Location = System::Drawing::Point(0, 0);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(391, 36);
			this->panel1->TabIndex = 2;
			this->panel1->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &EditForm::panel1_MouseDown);
			this->panel1->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &EditForm::panel1_MouseMove);
			this->panel1->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &EditForm::panel1_MouseUp);
			// 
			// panel2
			// 
			this->panel2->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->panel2->Controls->Add(this->EditBtn);
			this->panel2->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel2->Location = System::Drawing::Point(0, 288);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(391, 77);
			this->panel2->TabIndex = 3;
			// 
			// EditBtn
			// 
			this->EditBtn->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(66)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(44)));
			this->EditBtn->FlatAppearance->BorderSize = 0;
			this->EditBtn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->EditBtn->Font = (gcnew System::Drawing::Font(L"Arial", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->EditBtn->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->EditBtn->Location = System::Drawing::Point(128, 12);
			this->EditBtn->Name = L"EditBtn";
			this->EditBtn->Size = System::Drawing::Size(122, 53);
			this->EditBtn->TabIndex = 9;
			this->EditBtn->Text = L"Изменить";
			this->EditBtn->UseVisualStyleBackColor = false;
			this->EditBtn->Click += gcnew System::EventHandler(this, &EditForm::EditBtn_Click);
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
			this->panel9->Location = System::Drawing::Point(0, 36);
			this->panel9->Name = L"panel9";
			this->panel9->Size = System::Drawing::Size(148, 252);
			this->panel9->TabIndex = 4;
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
			// panel12
			// 
			this->panel12->Controls->Add(this->txtWeight);
			this->panel12->Controls->Add(this->txtCalories);
			this->panel12->Controls->Add(this->txtCarbs);
			this->panel12->Controls->Add(this->txtFats);
			this->panel12->Controls->Add(this->txtProteins);
			this->panel12->Controls->Add(this->txtProductName);
			this->panel12->Dock = System::Windows::Forms::DockStyle::Fill;
			this->panel12->Location = System::Drawing::Point(148, 36);
			this->panel12->Name = L"panel12";
			this->panel12->Size = System::Drawing::Size(243, 252);
			this->panel12->TabIndex = 5;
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
			this->txtWeight->Size = System::Drawing::Size(243, 33);
			this->txtWeight->TabIndex = 5;
			this->txtWeight->TextChanged += gcnew System::EventHandler(this, &EditForm::txtWeight_TextChanged);
			this->txtWeight->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &EditForm::txtWeight_KeyPress);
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
			this->txtCalories->Size = System::Drawing::Size(243, 33);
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
			this->txtCarbs->Size = System::Drawing::Size(243, 33);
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
			this->txtFats->Size = System::Drawing::Size(243, 33);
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
			this->txtProteins->Size = System::Drawing::Size(243, 33);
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
			this->txtProductName->Size = System::Drawing::Size(243, 55);
			this->txtProductName->TabIndex = 0;
			// 
			// EditForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(210)), static_cast<System::Int32>(static_cast<System::Byte>(159)),
				static_cast<System::Int32>(static_cast<System::Byte>(152)));
			this->ClientSize = System::Drawing::Size(391, 365);
			this->Controls->Add(this->panel12);
			this->Controls->Add(this->panel9);
			this->Controls->Add(this->panel2);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Name = L"EditForm";
			this->Text = L"EditForm";
			this->panel1->ResumeLayout(false);
			this->panel2->ResumeLayout(false);
			this->panel9->ResumeLayout(false);
			this->panel12->ResumeLayout(false);
			this->panel12->PerformLayout();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void IniTxtBoxes(String^ name, Double proteins, Double fats, Double carbohydrates, Double calories, int weight)
	{
		txtProductName->Text = name;
		txtProteins->Text = proteins.ToString("F1");
		txtFats->Text = fats.ToString("F1");
		txtCarbs->Text = carbohydrates.ToString("F1");
		txtCalories->Text = calories.ToString("F1");
		txtWeight->Text = weight.ToString("F0");
	}
	private: System::Void IniProduct(int id, String^ name, Double proteins, Double fats, Double carbohydrates, Double calories, int weight)
	{
		proteins = proteins / weight * 100;
		fats = fats / weight * 100;
		carbohydrates = carbohydrates / weight * 100;
		calories = calories / weight * 100;
		weight = 100;

		product = gcnew Product(id, name, proteins, fats, carbohydrates, calories, weight);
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

	private: System::Void btn_close_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		this->Close();
	}
	private: System::Void EditBtn_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		int weight;
		if (!Int32::TryParse(txtWeight->Text, weight) || weight <= 0)
		{
			MessageBox::Show("Введите корректный вес продукта", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		Double prot, fats, carbs, calories;

		Int32::TryParse(txtWeight->Text, weight);

		Double::TryParse(txtProteins->Text, prot);
		Double::TryParse(txtFats->Text, fats);
		Double::TryParse(txtCarbs->Text, carbs);
		Double::TryParse(txtCalories->Text, calories);

		if (DatabaseManager::EditMeal(product->GetId(), prot, fats, carbs, calories, weight))
		{
			MessageBox::Show("Продукт изменен!", "Информация", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}


		this->Close();
	}

	private: System::Void panel1_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e)
	{
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			dragging = true;
			dragCursorPoint = Cursor->Position;
			dragFormPoint = this->Location;
		}
	}
	private: System::Void panel1_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) 
	{
		if (dragging)
		{
			Point difference = Point::Subtract(Cursor->Position, System::Drawing::Size(dragCursorPoint));
			this->Location = Point::Add(dragFormPoint, System::Drawing::Size(difference));
		}
	}
	private: System::Void panel1_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) 
	{
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			dragging = false;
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
	private: System::Void txtWeight_TextChanged(System::Object^ sender, System::EventArgs^ e) 
	{
		if (product != nullptr)
		{
			Double weight;
			if (Double::TryParse(txtWeight->Text, weight) && weight > 0)
			{
				txtProteins->Text = (product->GetProt() * (weight / 100)).ToString("F1");
				txtFats->Text = (product->GetFats() * (weight / 100)).ToString("F1");
				txtCarbs->Text = (product->GetCarbs() * (weight / 100)).ToString("F1");
				txtCalories->Text = (product->GetCalories() * (weight / 100)).ToString("F1");
			}
		}
	}
};
}
#endif
