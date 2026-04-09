#pragma once

#ifndef BMIForm_H
#define BMIForm_H

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;


namespace Zoje {

	/// <summary>
	/// Сводка для BMIForm
	/// </summary>
	public ref class BMIForm : public System::Windows::Forms::Form
	{
	public:
		BMIForm(void)
		{
			InitializeComponent();
			LoadGifToPB();
			//
			//TODO: добавьте код конструктора
			//
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~BMIForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btn_back;
	private: System::Windows::Forms::Label^ WeightLabel;
	private: System::Windows::Forms::Label^ HeightLabel;
	private: System::Windows::Forms::Label^ AgeLabel;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ WeightTextBox;
	private: System::Windows::Forms::TextBox^ HeightTextBox;
	private: System::Windows::Forms::TextBox^ AgeTextBox;
	private: System::Windows::Forms::Label^ BMILabel;
	private: System::Windows::Forms::Button^ BMIClcBtn;
	private: System::Windows::Forms::Label^ AdviceLabel;
	private: System::Windows::Forms::PictureBox^ BMIStatusPictureBox;
	private:

	private: void LoadGifToPB() {
		BMIStatusPictureBox->Image = Image::FromFile("images\\TestWaiting.gif");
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(BMIForm::typeid));
			this->btn_back = (gcnew System::Windows::Forms::Button());
			this->WeightLabel = (gcnew System::Windows::Forms::Label());
			this->HeightLabel = (gcnew System::Windows::Forms::Label());
			this->AgeLabel = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->WeightTextBox = (gcnew System::Windows::Forms::TextBox());
			this->HeightTextBox = (gcnew System::Windows::Forms::TextBox());
			this->AgeTextBox = (gcnew System::Windows::Forms::TextBox());
			this->BMILabel = (gcnew System::Windows::Forms::Label());
			this->BMIClcBtn = (gcnew System::Windows::Forms::Button());
			this->AdviceLabel = (gcnew System::Windows::Forms::Label());
			this->BMIStatusPictureBox = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->BMIStatusPictureBox))->BeginInit();
			this->SuspendLayout();
			// 
			// btn_back
			// 
			this->btn_back->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->btn_back->FlatAppearance->BorderSize = 0;
			this->btn_back->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btn_back->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btn_back->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btn_back->Location = System::Drawing::Point(31, 449);
			this->btn_back->Name = L"btn_back";
			this->btn_back->Size = System::Drawing::Size(219, 71);
			this->btn_back->TabIndex = 3;
			this->btn_back->Text = L"Назад";
			this->btn_back->UseVisualStyleBackColor = false;
			this->btn_back->Click += gcnew System::EventHandler(this, &BMIForm::btn_back_Click);
			// 
			// WeightLabel
			// 
			this->WeightLabel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->WeightLabel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20.25F));
			this->WeightLabel->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->WeightLabel->Location = System::Drawing::Point(32, 42);
			this->WeightLabel->Name = L"WeightLabel";
			this->WeightLabel->Size = System::Drawing::Size(218, 35);
			this->WeightLabel->TabIndex = 4;
			this->WeightLabel->Text = L"Вес кг.";
			// 
			// HeightLabel
			// 
			this->HeightLabel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->HeightLabel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20.25F));
			this->HeightLabel->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->HeightLabel->Location = System::Drawing::Point(32, 99);
			this->HeightLabel->Name = L"HeightLabel";
			this->HeightLabel->Size = System::Drawing::Size(218, 35);
			this->HeightLabel->TabIndex = 5;
			this->HeightLabel->Text = L"Рост см.";
			// 
			// AgeLabel
			// 
			this->AgeLabel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->AgeLabel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20.25F));
			this->AgeLabel->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->AgeLabel->Location = System::Drawing::Point(32, 163);
			this->AgeLabel->Name = L"AgeLabel";
			this->AgeLabel->Size = System::Drawing::Size(218, 35);
			this->AgeLabel->TabIndex = 6;
			this->AgeLabel->Text = L"Возраст > 0 лет";
			// 
			// label2
			// 
			this->label2->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20.25F));
			this->label2->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label2->Location = System::Drawing::Point(31, 228);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(219, 72);
			this->label2->TabIndex = 7;
			this->label2->Text = L"Ваш индекс массы тела";
			// 
			// WeightTextBox
			// 
			this->WeightTextBox->BackColor = System::Drawing::Color::White;
			this->WeightTextBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->WeightTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->WeightTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->WeightTextBox->Location = System::Drawing::Point(274, 42);
			this->WeightTextBox->MaxLength = 3;
			this->WeightTextBox->Multiline = true;
			this->WeightTextBox->Name = L"WeightTextBox";
			this->WeightTextBox->Size = System::Drawing::Size(221, 35);
			this->WeightTextBox->TabIndex = 8;
			this->WeightTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &BMIForm::WeightTextBox_KeyPress);
			// 
			// HeightTextBox
			// 
			this->HeightTextBox->BackColor = System::Drawing::Color::White;
			this->HeightTextBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->HeightTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->HeightTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->HeightTextBox->Location = System::Drawing::Point(274, 99);
			this->HeightTextBox->MaxLength = 3;
			this->HeightTextBox->Multiline = true;
			this->HeightTextBox->Name = L"HeightTextBox";
			this->HeightTextBox->Size = System::Drawing::Size(221, 35);
			this->HeightTextBox->TabIndex = 9;
			this->HeightTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &BMIForm::HeightTextBox_KeyPress);
			// 
			// AgeTextBox
			// 
			this->AgeTextBox->BackColor = System::Drawing::Color::White;
			this->AgeTextBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->AgeTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->AgeTextBox->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->AgeTextBox->Location = System::Drawing::Point(274, 161);
			this->AgeTextBox->MaxLength = 3;
			this->AgeTextBox->Multiline = true;
			this->AgeTextBox->Name = L"AgeTextBox";
			this->AgeTextBox->Size = System::Drawing::Size(221, 35);
			this->AgeTextBox->TabIndex = 10;
			this->AgeTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &BMIForm::AgeTextBox_KeyPress);
			// 
			// BMILabel
			// 
			this->BMILabel->BackColor = System::Drawing::Color::White;
			this->BMILabel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->BMILabel->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->BMILabel->Location = System::Drawing::Point(274, 228);
			this->BMILabel->Name = L"BMILabel";
			this->BMILabel->Size = System::Drawing::Size(221, 72);
			this->BMILabel->TabIndex = 11;
			this->BMILabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// BMIClcBtn
			// 
			this->BMIClcBtn->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(106)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
				static_cast<System::Int32>(static_cast<System::Byte>(61)));
			this->BMIClcBtn->FlatAppearance->BorderSize = 0;
			this->BMIClcBtn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->BMIClcBtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->BMIClcBtn->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->BMIClcBtn->Location = System::Drawing::Point(31, 326);
			this->BMIClcBtn->Name = L"BMIClcBtn";
			this->BMIClcBtn->Size = System::Drawing::Size(219, 108);
			this->BMIClcBtn->TabIndex = 12;
			this->BMIClcBtn->Text = L"Рассчет ИМТ";
			this->BMIClcBtn->UseVisualStyleBackColor = false;
			this->BMIClcBtn->Click += gcnew System::EventHandler(this, &BMIForm::BMIClcBtn_Click);
			// 
			// AdviceLabel
			// 
			this->AdviceLabel->BackColor = System::Drawing::Color::White;
			this->AdviceLabel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->AdviceLabel->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->AdviceLabel->Location = System::Drawing::Point(274, 326);
			this->AdviceLabel->Name = L"AdviceLabel";
			this->AdviceLabel->Size = System::Drawing::Size(221, 194);
			this->AdviceLabel->TabIndex = 13;
			this->AdviceLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// BMIStatusPictureBox
			// 
			this->BMIStatusPictureBox->Location = System::Drawing::Point(519, 42);
			this->BMIStatusPictureBox->Name = L"BMIStatusPictureBox";
			this->BMIStatusPictureBox->Size = System::Drawing::Size(567, 478);
			this->BMIStatusPictureBox->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->BMIStatusPictureBox->TabIndex = 14;
			this->BMIStatusPictureBox->TabStop = false;
			// 
			// BMIForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(203)), static_cast<System::Int32>(static_cast<System::Byte>(158)),
				static_cast<System::Int32>(static_cast<System::Byte>(151)));
			this->ClientSize = System::Drawing::Size(1113, 591);
			this->Controls->Add(this->BMIStatusPictureBox);
			this->Controls->Add(this->AdviceLabel);
			this->Controls->Add(this->BMIClcBtn);
			this->Controls->Add(this->BMILabel);
			this->Controls->Add(this->AgeTextBox);
			this->Controls->Add(this->HeightTextBox);
			this->Controls->Add(this->WeightTextBox);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->AgeLabel);
			this->Controls->Add(this->HeightLabel);
			this->Controls->Add(this->WeightLabel);
			this->Controls->Add(this->btn_back);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Name = L"BMIForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->BMIStatusPictureBox))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: void MaskForTextBox(System::Windows::Forms::KeyPressEventArgs^ letter)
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
		Application::Exit();
	}
	private: System::Void btn_back_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		this->Hide();
	}
	private: System::Void WeightTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e) 
	{
		MaskForTextBox(e);
	}
	private: System::Void HeightTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e) 
	{
		MaskForTextBox(e);
	}
	private: System::Void AgeTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e) 
	{
		MaskForTextBox(e);
	}
	  
	private: System::Void BMIClcBtn_Click(System::Object^ sender, System::EventArgs^ e) 
	{
		if (true)
		{
			int Weight, Height, Age;
			Int32::TryParse(WeightTextBox->Text, Weight);
			Int32::TryParse(HeightTextBox->Text, Height);
			Int32::TryParse(AgeTextBox->Text, Age);
			float BMI;


			if (!Weight || !Height || !Age)
			{
				BMILabel->Text = "Введите все значения";
				return;
			}
			if (Weight == 0 || Height == 0 || Age == 0)
			{
				BMILabel->Text = "Введены некорректные значения";
				return;
			}

			BMI = Weight / ((float)(Height * Height) / 10000) + (float)(0.01 * Age);
			if (BMI < 10 || BMI > 300)
			{
				BMILabel->Text = "Введены некорректные значения";
				return;
			}
			BMILabel->Text = BMI.ToString("F2");

			if (BMI < 18.5) {
				BMILabel->ForeColor = System::Drawing::Color::Blue;
				BMILabel->Text += " - Недостаток веса";
				AdviceLabel->Text = "Добавь немного активности и сбалансированного питания, чтобы стать сильнее!:)";
				BMIStatusPictureBox->Image = Image::FromFile("images\\lessThanNeeded.png");
			}
			else if (BMI >= 18.5 && BMI < 25) {
				BMILabel->ForeColor = System::Drawing::Color::Green;
				BMILabel->Text += " - Нормальный вес";
				AdviceLabel->Text = "Ты в отличной форме! Продолжай заботиться о себе и наслаждайся жизнью но не забывай держать баланс!";
				BMIStatusPictureBox->Image = Image::FromFile("images\\GoodForm.png");
			}
			else if (BMI >= 25 && BMI < 30) {
				BMILabel->ForeColor = System::Drawing::Color::Orange;
				BMILabel->Text += " - Предожирение";
				AdviceLabel->Text = "Небольшие изменения в питании и активности помогут тебе чувствовать себя лучше!";
				BMIStatusPictureBox->Image = Image::FromFile("images\\ExcessWeight.png");
			}
			else if (BMI >= 30 && BMI < 35) {
				BMILabel->ForeColor = System::Drawing::Color::DarkOrange;
				BMILabel->Text += " - Ожирение 1 степени";
				AdviceLabel->Text = "Каждый шаг важен! Начни с малого, и ты увидишь, как меняется твое тело и настроение!";
				BMIStatusPictureBox->Image = Image::FromFile("images\\Obese_class-I_.png");
			}
			else if (BMI >= 35 && BMI < 40) {
				BMILabel->ForeColor = System::Drawing::Color::Red;
				BMILabel->Text += " - Ожирение 2 степени";
				AdviceLabel->Text = "Обратитесь за поддержкой к специалистам!";
				BMIStatusPictureBox->Image = Image::FromFile("images\\Obese_class-II_.png");
			}
			else {
				BMILabel->ForeColor = System::Drawing::Color::DarkRed;
				BMILabel->Text += " - Ожирение 3 степени";
				AdviceLabel->Text = "Начни с маленьких шагов вместе со специалистом!";
				BMIStatusPictureBox->Image = Image::FromFile("images\\Obese_class-III_.png");
			}
		}
	}
};
}
#endif // !BMIForm