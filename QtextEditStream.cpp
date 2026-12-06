#include "QTextEditStream.h"

QTextEditStream::QTextEditStream(QTextEdit *textEdit, const std::string& fileName)
    : m_textEdit(textEdit),
      m_file(fileName, std::ios::out)   // sobrescribe el archivo
{}

QTextEditStream::~QTextEditStream()
{
    sync();
    m_file.close();
}

std::streambuf::int_type QTextEditStream::overflow(int_type v)
{
    if (v == traits_type::eof())
        return traits_type::not_eof(v);

    char c = static_cast<char>(v);

    // escribir en archivo
    if (m_file.is_open()) {
        m_file.put(c);
        m_file.flush();
    }

    // escribir en QTextEdit
    if (c == '\n') {
        if (!m_buffer.empty()) {
            m_textEdit->append(QString::fromStdString(m_buffer));
            m_buffer.clear();
        } else {
            m_textEdit->append("");
        }
    } else {
        m_buffer += c;
    }

    return v;
}

std::streamsize QTextEditStream::xsputn(const char *p, std::streamsize n)
{
    // escribir bloque completo en archivo
    if (m_file.is_open()) {
        m_file.write(p, n);
        m_file.flush();
    }

    // acumular para QTextEdit
    m_buffer.append(p, n);

    std::size_t pos;
    while ((pos = m_buffer.find('\n')) != std::string::npos) {
        m_textEdit->append(QString::fromStdString(m_buffer.substr(0, pos)));
        m_buffer.erase(0, pos + 1);
    }

    return n;
}

int QTextEditStream::sync()
{
    if (m_file.is_open())
        m_file.flush();

    if (!m_buffer.empty()) {
        m_textEdit->append(QString::fromStdString(m_buffer));
        m_buffer.clear();
    }

    return 0;
}

void QTextEditStream::clearLog()
{
    // Cerrar el archivo actual
    if (m_file.is_open())
        m_file.close();

    // Reabrirlo en modo overwrite (borra contenido)
    m_file.open("game_log.txt", std::ios::out);

    // Limpiar buffer interno
    m_buffer.clear();
}