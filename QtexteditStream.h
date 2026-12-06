#ifndef QTEXTEDITSTREAM_H
#define QTEXTEDITSTREAM_H

#include <streambuf>
#include <string>
#include <fstream>
#include <QTextEdit>

class QTextEditStream : public std::streambuf
{
public:
    explicit QTextEditStream(QTextEdit *textEdit,
                             const std::string& fileName = "game_log.txt");
    ~QTextEditStream();
    void clearLog();
protected:
    virtual int_type overflow(int_type v) override;
    virtual std::streamsize xsputn(const char *p, std::streamsize n) override;
    virtual int sync() override;

private:
    QTextEdit *m_textEdit;
    std::string m_buffer;
    std::ofstream m_file;
    
};

#endif