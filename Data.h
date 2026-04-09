#pragma once

#ifndef DATA_H
#define DATA_H

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::IO;
using namespace System::Data::SQLite;

namespace Zoje
{
    public ref class Product
    {
    public:
        Product() {}
        Product(String^ name, Double proteins, Double fats, Double carbohydrates, Double calories, int weight) : name_(name),
            proteins_(proteins), fats_(fats), carbohydrates_(carbohydrates), calories_(calories), weight_(weight) {
        }
        Product(int id, String^ name, Double proteins, Double fats, Double carbohydrates, Double calories, int weight) : id_(id), name_(name),
            proteins_(proteins), fats_(fats), carbohydrates_(carbohydrates), calories_(calories), weight_(weight) {
        }

        int GetId() { return id_; }
        String^ GetName() { return name_; }
        Double GetProt() { return proteins_; }
        Double GetFats() { return fats_; }
        Double GetCarbs() { return carbohydrates_; }
        Double GetCalories() { return calories_; }

    private:
        int id_;
        String^ name_;
        Double proteins_;
        Double fats_;
        Double carbohydrates_;
        Double calories_;
        int weight_;
    };

    public ref class TotalFoodNutrients 
    {
    public:
        TotalFoodNutrients() {}
        TotalFoodNutrients(int totalCalories, Double totalProtein, Double totalFats, Double totalCarbs) : 
            totalCalories_(totalCalories), totalProteins_(totalProtein), totalFats_(totalFats), totalCarbs_(totalCarbs) {}

        int GetTotalCalories() { return totalCalories_;  }
        Double GetTotalProteins() { return totalProteins_; }
        Double GetTotalFats() { return totalFats_; }
        Double GetTotalCarbs() { return totalCarbs_; }

    private:
        int totalCalories_;
        Double totalProteins_;
        Double totalFats_;
        Double totalCarbs_;
    };

    public ref class DatabaseManager
    {
    private:
        static SQLiteConnection^ connection = nullptr;
        static String^ dbPath = "NutritionDiary.sqlite";
        static Object^ lockObject = gcnew Object();
        static bool isInitialized = false;

        DatabaseManager() {}

        static void CreateTables()
        {
            try
            {
                String^ createProductTable =
                    "CREATE TABLE IF NOT EXISTS ProductTable ("
                    "ProductID INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "ProductName TEXT NOT NULL UNIQUE, "
                    "Proteins REAL NOT NULL, "
                    "Fats REAL NOT NULL, "
                    "Carbohydrates REAL NOT NULL, "
                    "Calories REAL NOT NULL)";

                String^ createMealsTable =
                    "CREATE TABLE IF NOT EXISTS meals ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "mealTypeNum INTEGER NOT NULL, "
                    "date TEXT NOT NULL, "
                    "product_name TEXT NOT NULL, "
                    "proteins REAL NOT NULL, "
                    "fats REAL NOT NULL, "
                    "carbohydrates REAL NOT NULL, "
                    "calories REAL NOT NULL, "
                    "weight INTEGER NOT NULL)";

                SQLiteCommand^ cmd1 = gcnew SQLiteCommand(createProductTable, connection);
                SQLiteCommand^ cmd2 = gcnew SQLiteCommand(createMealsTable, connection);

                cmd1->ExecuteNonQuery();
                cmd2->ExecuteNonQuery();

                CreateUserSettingsTable();
            }
            catch (Exception^ ex)
            {
                throw gcnew Exception("Ошибка создания таблиц: " + ex->Message);
            }

        }

        static void CreateUserSettingsTable()
        {
            try
            {
                String^ createSettingsTable =
                    "CREATE TABLE IF NOT EXISTS UserSettings ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "target_calories INTEGER NOT NULL DEFAULT 2200, "
                    "target_proteins REAL NOT NULL DEFAULT 110, "
                    "target_fats REAL NOT NULL DEFAULT 70, "
                    "target_carbs REAL NOT NULL DEFAULT 250)";

                SQLiteCommand^ cmd = gcnew SQLiteCommand(createSettingsTable, connection);
                cmd->ExecuteNonQuery();

                String^ checkQuery = "SELECT COUNT(*) FROM UserSettings";
                SQLiteCommand^ checkCmd = gcnew SQLiteCommand(checkQuery, connection);
                int count = Convert::ToInt32(checkCmd->ExecuteScalar());

                if (count == 0)
                {
                    String^ insertQuery = "INSERT INTO UserSettings (target_calories, target_proteins, target_fats, target_carbs) VALUES (2200, 110, 70, 250)";
                    SQLiteCommand^ insertCmd = gcnew SQLiteCommand(insertQuery, connection);
                    insertCmd->ExecuteNonQuery();
                }
            }
            catch (Exception^ ex)
            {
                // Игнорируем ошибку если таблица уже существует
            }
        }

        

        static void AddSampleProducts()
        {
            try
            {
                String^ checkQuery = "SELECT COUNT(*) FROM ProductTable";
                SQLiteCommand^ checkCmd = gcnew SQLiteCommand(checkQuery, connection);
                int count = Convert::ToInt32(checkCmd->ExecuteScalar());

                if (count == 0)
                {
                    array<String^>^ sampleProducts = {
                        "INSERT INTO ProductTable (ProductName, Proteins, Fats, Carbohydrates, Calories) VALUES ('Яблоко', 0.3, 0.2, 14.0, 52.0)",
                        "INSERT INTO ProductTable (ProductName, Proteins, Fats, Carbohydrates, Calories) VALUES ('Куриная грудка', 23.0, 1.5, 0.0, 110.0)",
                        "INSERT INTO ProductTable (ProductName, Proteins, Fats, Carbohydrates, Calories) VALUES ('Рис вареный', 2.7, 0.3, 28.0, 130.0)",
                        "INSERT INTO ProductTable (ProductName, Proteins, Fats, Carbohydrates, Calories) VALUES ('Творог', 16.0, 5.0, 3.0, 120.0)",
                        "INSERT INTO ProductTable (ProductName, Proteins, Fats, Carbohydrates, Calories) VALUES ('Овсянка', 12.0, 6.0, 60.0, 350.0)",
                        "INSERT INTO ProductTable (ProductName, Proteins, Fats, Carbohydrates, Calories) VALUES ('Яйцо куриное', 12.0, 11.0, 1.0, 155.0)"
                    };

                    for each(String ^ query in sampleProducts)
                    {
                        SQLiteCommand^ cmd = gcnew SQLiteCommand(query, connection);
                        cmd->ExecuteNonQuery();
                    }
                }
            }
            catch (System::Exception^ ex)
            {
                
            }
        }

    public:
        static bool Initialize()
        {
            System::Threading::Monitor::Enter(lockObject);
            try
            {
                if (!isInitialized)
                {
                    try
                    {
                        String^ connectionString = String::Format("Data Source={0};Version=3;", dbPath);
                        connection = gcnew SQLiteConnection(connectionString);

                        if (!System::IO::File::Exists(dbPath))
                        {
                            SQLiteConnection::CreateFile(dbPath);
                        }

                        connection->Open();
                        CreateTables();
                        AddSampleProducts();

                        isInitialized = true;
                        return true;
                    }
                    catch (Exception^ ex)
                    {
                        MessageBox::Show("Критическая ошибка инициализации БД: " + ex->Message, "Ошибка",
                            MessageBoxButtons::OK, MessageBoxIcon::Error);
                        return false;
                    }
                }
                return true;
            }
            finally
            {
                System::Threading::Monitor::Exit(lockObject);
            }
        }

        static property SQLiteConnection^ Connection
        {
            SQLiteConnection ^ get()
            {
                if (!isInitialized)
                {
                    throw gcnew InvalidOperationException("База данных не инициализирована.");
                }
                return connection;
            }
        }

            static DataTable^ GetAllProducts()
        {
            DataTable^ dt = gcnew DataTable();
            try
            {
                String^ query = "SELECT * FROM ProductTable ORDER BY ProductName";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                SQLiteDataAdapter^ adapter = gcnew SQLiteDataAdapter(cmd);
                adapter->Fill(dt);
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка чтения продуктов: " + ex->Message);
            }
            return dt;
        }

        static bool AddProduct(String^ name, double proteins, double fats, double carbs, double calories)
        {
            try
            {
                String^ query = "INSERT INTO ProductTable (ProductName, Proteins, Fats, Carbohydrates, Calories) VALUES (@name, @proteins, @fats, @carbs, @calories)";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@name", name);
                cmd->Parameters->AddWithValue("@proteins", proteins);
                cmd->Parameters->AddWithValue("@fats", fats);
                cmd->Parameters->AddWithValue("@carbs", carbs);
                cmd->Parameters->AddWithValue("@calories", calories);

                return cmd->ExecuteNonQuery() > 0;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка добавления продукта: " + ex->Message);
                return false;
            }
        }

        static bool UpdateProduct(int productId, String^ name, double proteins, double fats, double carbs, double calories)
        {
            try
            {
                String^ query = "UPDATE ProductTable SET ProductName = @name, Proteins = @proteins, Fats = @fats, Carbohydrates = @carbs, Calories = @calories WHERE ProductID = @id";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@name", name);
                cmd->Parameters->AddWithValue("@proteins", proteins);
                cmd->Parameters->AddWithValue("@fats", fats);
                cmd->Parameters->AddWithValue("@carbs", carbs);
                cmd->Parameters->AddWithValue("@calories", calories);
                cmd->Parameters->AddWithValue("@id", productId);

                return cmd->ExecuteNonQuery() > 0;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка обновления продукта: " + ex->Message);
                return false;
            }
        }

        static bool DeleteProduct(int productId)
        {
            try
            {
                String^ query = "DELETE FROM ProductTable WHERE ProductID = @id";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@id", productId);

                return cmd->ExecuteNonQuery() > 0;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка удаления продукта: " + ex->Message);
                return false;
            }
        }

        static bool AddMeal(String^ productName, Double proteins, Double fats, Double carbs, Double calories, int weight, int mealType, DateTime date)
        {
            try
            {
                String^ query = "INSERT INTO meals (mealTypeNum, date, product_name, proteins, fats, carbohydrates, calories, weight) VALUES (@mealType, @date, @productName, @proteins, @fats, @carbs, @calories, @weight)";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@mealType", mealType);
                cmd->Parameters->AddWithValue("@date", date.ToString("yyyy-MM-dd"));
                cmd->Parameters->AddWithValue("@productName", productName);
                cmd->Parameters->AddWithValue("@proteins", proteins);
                cmd->Parameters->AddWithValue("@fats", fats);
                cmd->Parameters->AddWithValue("@carbs", carbs);
                cmd->Parameters->AddWithValue("@calories", calories);
                cmd->Parameters->AddWithValue("@weight", weight);

                return cmd->ExecuteNonQuery() > 0;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка добавления приема пищи: " + ex->Message);
                return false;
            }
        }

        static bool EditMeal(int mealId, double proteins, double fats, double carbs, double calories, int weight)
        {
            try
            {
                String^ query = "UPDATE meals SET weight = @weight, proteins = @proteins, fats = @fats, carbohydrates = @carbs, calories = @calories WHERE id = @id";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@proteins", proteins);
                cmd->Parameters->AddWithValue("@fats", fats);
                cmd->Parameters->AddWithValue("@carbs", carbs);
                cmd->Parameters->AddWithValue("@calories", calories);
                cmd->Parameters->AddWithValue("@weight", weight);
                cmd->Parameters->AddWithValue("@id", mealId);

                return cmd->ExecuteNonQuery() > 0;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка редактирования приема пищи: " + ex->Message);
                return false;
            }
        }

        static bool DeleteMeal(int mealId) 
        {
            try
            {
                String^ query = "DELETE FROM meals WHERE id = @id";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@id", mealId);

                return cmd->ExecuteNonQuery() > 0;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка удаления продукта: " + ex->Message);
                return false;
            }
        }

        static DataTable^ GetMealByDateAndType(int mealType, DateTime date)
        {
            DataTable^ dt = gcnew DataTable();
            try
            {
                String^ query = "SELECT id, product_name as [Продукт], weight as [Вес], "
                    "calories as [Калории], proteins as [Белки], fats as [Жиры], carbohydrates as [Углеводы] "
                    "FROM meals WHERE date = @date AND mealTypeNum = @mealType "
                    "ORDER BY product_name";

                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@date", date.ToString("yyyy-MM-dd"));
                cmd->Parameters->AddWithValue("@mealType", mealType);

                SQLiteDataAdapter^ adapter = gcnew SQLiteDataAdapter(cmd);
                adapter->Fill(dt);
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка чтения приемов пищи: " + ex->Message);
            }
            return dt;
        }

        static DataTable^ GetDailyStatistics(DateTime date)
        {
            DataTable^ dt = gcnew DataTable();
            try
            {
                String^ query = "SELECT mealTypeNum, SUM(calories) as total_calories, SUM(proteins) as total_proteins, "
                    "SUM(fats) as total_fats, SUM(carbohydrates) as total_carbs "
                    "FROM meals WHERE date = @date "
                    "GROUP BY mealTimeNum";

                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@date", date.ToString("yyyy-MM-dd"));

                SQLiteDataAdapter^ adapter = gcnew SQLiteDataAdapter(cmd);
                adapter->Fill(dt);
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка получения статистики: " + ex->Message);
            }
            return dt;
        }

        static bool GetUserSettings(int% targetCalories, double% targetProteins, double% targetFats, double% targetCarbs)
        {
            try
            {
                String^ query = "SELECT target_calories, target_proteins, target_fats, target_carbs FROM UserSettings WHERE id = 1";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                SQLiteDataReader^ reader = cmd->ExecuteReader();

                if (reader->Read())
                {
                    targetCalories = Convert::ToInt32(reader["target_calories"]);
                    targetProteins = Convert::ToDouble(reader["target_proteins"]);
                    targetFats = Convert::ToDouble(reader["target_fats"]);
                    targetCarbs = Convert::ToDouble(reader["target_carbs"]);
                    reader->Close();
                    return true;
                }
                reader->Close();
                return false;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка загрузки настроек: " + ex->Message);
                return false;
            }
        }

        static bool SaveUserSettings(int targetCalories, double targetProteins, double targetFats, double targetCarbs)
        {
            try
            {
                String^ query = "UPDATE UserSettings SET target_calories = @calories, target_proteins = @proteins, target_fats = @fats, target_carbs = @carbs WHERE id = 1";
                SQLiteCommand^ cmd = gcnew SQLiteCommand(query, Connection);
                cmd->Parameters->AddWithValue("@calories", targetCalories);
                cmd->Parameters->AddWithValue("@proteins", targetProteins);
                cmd->Parameters->AddWithValue("@fats", targetFats);
                cmd->Parameters->AddWithValue("@carbs", targetCarbs);

                return cmd->ExecuteNonQuery() > 0;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Ошибка сохранения настроек: " + ex->Message);
                return false;
            }
        }
    };
}
#endif
