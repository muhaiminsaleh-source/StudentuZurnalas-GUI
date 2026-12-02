#pragma once
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <msclr/marshal_cppstd.h>
#include "Student.h"

namespace StudentuZurnalas {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class MyForm : public System::Windows::Forms::Form
    {
    public:
        MyForm(void)
        {
            InitializeComponent();
            students = new std::vector<Student>();
        }

    protected:
        ~MyForm()
        {
            if (components)
            {
                delete components;
            }
            delete students;
        }

    private:
        std::vector<Student>* students;
        System::Windows::Forms::MenuStrip^ menuStrip1;
        System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ openFileToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ saveDataToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ saveResultToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ helpToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ aboutToolStripMenuItem;
        System::Windows::Forms::TextBox^ textBox1;
        System::Windows::Forms::OpenFileDialog^ openFileDialog1;
        System::Windows::Forms::SaveFileDialog^ saveFileDialog1;
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
            this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->openFileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->saveDataToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->saveResultToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->helpToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->aboutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->textBox1 = (gcnew System::Windows::Forms::TextBox());
            this->openFileDialog1 = (gcnew System::Windows::Forms::OpenFileDialog());
            this->saveFileDialog1 = (gcnew System::Windows::Forms::SaveFileDialog());
            this->menuStrip1->SuspendLayout();
            this->SuspendLayout();

            this->menuStrip1->Items->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2) {
                this->fileToolStripMenuItem, this->helpToolStripMenuItem
            });
            this->menuStrip1->Location = System::Drawing::Point(0, 0);
            this->menuStrip1->Name = L"menuStrip1";
            this->menuStrip1->Size = System::Drawing::Size(684, 24);
            this->menuStrip1->TabIndex = 0;

            this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(4) {
                this->openFileToolStripMenuItem, this->saveDataToolStripMenuItem, this->saveResultToolStripMenuItem, this->exitToolStripMenuItem
            });
            this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
            this->fileToolStripMenuItem->Size = System::Drawing::Size(37, 20);
            this->fileToolStripMenuItem->Text = L"File";

            this->openFileToolStripMenuItem->Name = L"openFileToolStripMenuItem";
            this->openFileToolStripMenuItem->Size = System::Drawing::Size(180, 22);
            this->openFileToolStripMenuItem->Text = L"Open File";
            this->openFileToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::openFileToolStripMenuItem_Click);

            this->saveDataToolStripMenuItem->Name = L"saveDataToolStripMenuItem";
            this->saveDataToolStripMenuItem->Size = System::Drawing::Size(180, 22);
            this->saveDataToolStripMenuItem->Text = L"Save Data";
            this->saveDataToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::saveDataToolStripMenuItem_Click);

            this->saveResultToolStripMenuItem->Name = L"saveResultToolStripMenuItem";
            this->saveResultToolStripMenuItem->Size = System::Drawing::Size(180, 22);
            this->saveResultToolStripMenuItem->Text = L"Save Result File";
            this->saveResultToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::saveResultToolStripMenuItem_Click);

            this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
            this->exitToolStripMenuItem->Size = System::Drawing::Size(180, 22);
            this->exitToolStripMenuItem->Text = L"Exit";
            this->exitToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::exitToolStripMenuItem_Click);

            this->helpToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(1) {
                this->aboutToolStripMenuItem
            });
            this->helpToolStripMenuItem->Name = L"helpToolStripMenuItem";
            this->helpToolStripMenuItem->Size = System::Drawing::Size(44, 20);
            this->helpToolStripMenuItem->Text = L"Help";

            this->aboutToolStripMenuItem->Name = L"aboutToolStripMenuItem";
            this->aboutToolStripMenuItem->Size = System::Drawing::Size(120, 22);
            this->aboutToolStripMenuItem->Text = L"About";
            this->aboutToolStripMenuItem->Click += gcnew System::EventHandler(this, &MyForm::aboutToolStripMenuItem_Click);

            this->textBox1->Dock = System::Windows::Forms::DockStyle::Fill;
            this->textBox1->Font = (gcnew System::Drawing::Font(L"Consolas", 10));
            this->textBox1->Location = System::Drawing::Point(0, 24);
            this->textBox1->Multiline = true;
            this->textBox1->Name = L"textBox1";
            this->textBox1->ScrollBars = System::Windows::Forms::ScrollBars::Both;
            this->textBox1->Size = System::Drawing::Size(684, 437);
            this->textBox1->TabIndex = 1;

            this->ClientSize = System::Drawing::Size(684, 461);
            this->Controls->Add(this->textBox1);
            this->Controls->Add(this->menuStrip1);
            this->MainMenuStrip = this->menuStrip1;
            this->Name = L"MyForm";
            this->Text = L"Studentu Zurnalas v1.0";
            this->menuStrip1->ResumeLayout(false);
            this->menuStrip1->PerformLayout();
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        System::Void openFileToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            openFileDialog1->Filter = "Text Files (*.txt)|*.txt|All Files (*.*)|*.*";
            if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                std::string path = msclr::interop::marshal_as<std::string>(openFileDialog1->FileName);
                std::ifstream fin(path);
                if (!fin.is_open())
                {
                    MessageBox::Show("Could not open file.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return;
                }

                students->clear();
                std::string line;
                std::getline(fin, line);

                while (std::getline(fin, line))
                {
                    if (line.empty()) continue;
                    std::stringstream ss(line);
                    Student s;
                    ss >> s.name >> s.surname;

                    std::vector<int> nums;
                    int val;
                    while (ss >> val)
                    {
                        nums.push_back(val);
                    }

                    if (!nums.empty())
                    {
                        s.exam = nums.back();
                        nums.pop_back();
                        s.hw = nums;
                        s.calculateFinal();
                        students->push_back(s);
                    }
                }
                fin.close();

                std::stringstream out;
                out << std::left << std::setw(15) << "Name"
                    << std::setw(15) << "Surname"
                    << std::setw(10) << "Final" << "\r\n";
                out << std::string(40, '-') << "\r\n";

                for (const auto& s : *students)
                {
                    out << std::left << std::setw(15) << s.name
                        << std::setw(15) << s.surname
                        << std::fixed << std::setprecision(2) << s.finalGrade << "\r\n";
                }

                textBox1->Text = gcnew String(out.str().c_str());
            }
        }

        System::Void saveDataToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            saveFileDialog1->Filter = "Text Files (*.txt)|*.txt|All Files (*.*)|*.*";
            if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                std::string path = msclr::interop::marshal_as<std::string>(saveFileDialog1->FileName);
                std::ofstream fout(path);
                if (!fout.is_open())
                {
                    MessageBox::Show("Could not save file.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return;
                }

                std::string content = msclr::interop::marshal_as<std::string>(textBox1->Text);
                fout << content;
                fout.close();
                MessageBox::Show("Data saved successfully.", "Saved", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }

        System::Void saveResultToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (students->empty())
            {
                MessageBox::Show("Open a student file first.", "Warning", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            saveFileDialog1->Filter = "Text Files (*.txt)|*.txt|All Files (*.*)|*.*";
            if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                std::vector<Student> passed;
                std::vector<Student> failed;

                for (const auto& s : *students)
                {
                    if (s.finalGrade >= 5.0)
                        passed.push_back(s);
                    else
                        failed.push_back(s);
                }

                std::sort(passed.begin(), passed.end(), compareStudents);
                std::sort(failed.begin(), failed.end(), compareStudents);

                std::stringstream out;
                out << "PASSED STUDENTS\r\n";
                out << std::left << std::setw(15) << "Name" << std::setw(15) << "Surname" << "Final\r\n";
                out << std::string(40, '-') << "\r\n";
                for (const auto& s : passed)
                {
                    out << std::left << std::setw(15) << s.name
                        << std::setw(15) << s.surname
                        << std::fixed << std::setprecision(2) << s.finalGrade << "\r\n";
                }

                out << "\r\nFAILED STUDENTS\r\n";
                out << std::left << std::setw(15) << "Name" << std::setw(15) << "Surname" << "Final\r\n";
                out << std::string(40, '-') << "\r\n";
                for (const auto& s : failed)
                {
                    out << std::left << std::setw(15) << s.name
                        << std::setw(15) << s.surname
                        << std::fixed << std::setprecision(2) << s.finalGrade << "\r\n";
                }

                std::string path = msclr::interop::marshal_as<std::string>(saveFileDialog1->FileName);
                std::ofstream fout(path);
                fout << out.str();
                fout.close();

                textBox1->Text = gcnew String(out.str().c_str());
                MessageBox::Show("Result file saved.", "Done", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
        }

        System::Void aboutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            MessageBox::Show("Studentu Zurnalas v1.0\nAuthor: Muhaimin Saleh\nOrganization: VVK", "About", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        System::Void exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            Application::Exit();
        }
    };
}