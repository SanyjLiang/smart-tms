#pragma once

#ifndef _HTTP_DOWNLOAD_HELPER_H_
#define _HTTP_DOWNLOAD_HELPER_H_

#include <string>

/**
 * 文件下载响应头构造工具（纯标准库，便于单测）
 */
namespace http_download
{
	/**
	 * 去掉路径部分，只保留文件名，防止把服务器路径带进响应头
	 */
	inline std::string baseName(const std::string& name)
	{
		const std::string::size_type pos = name.find_last_of("/\\");
		return pos == std::string::npos ? name : name.substr(pos + 1);
	}

	/**
	 * RFC 5987 的 attr-char 百分号编码（按 UTF-8 字节处理）
	 */
	inline std::string percentEncode(const std::string& value)
	{
		static const char* kHex = "0123456789ABCDEF";
		std::string out;
		out.reserve(value.size() * 3);
		for (unsigned char c : value)
		{
			const bool attrChar =
				(c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
				(c >= '0' && c <= '9') ||
				c == '!' || c == '#' || c == '$' || c == '&' || c == '+' ||
				c == '-' || c == '.' || c == '^' || c == '_' || c == '`' ||
				c == '|' || c == '~';
			if (attrChar)
			{
				out.push_back(static_cast<char>(c));
			}
			else
			{
				out.push_back('%');
				out.push_back(kHex[c >> 4]);
				out.push_back(kHex[c & 0x0F]);
			}
		}
		return out;
	}

	/**
	 * 构造 Content-Disposition
	 *
	 * 同时给出 ASCII 回退名和 RFC 5987 的 filename*，
	 * 浏览器优先使用 filename*，旧客户端退化为 ASCII 名。
	 */
	inline std::string buildContentDisposition(const std::string& utf8Name)
	{
		// 只保留最后一段，并过滤 CR/LF、引号、反斜杠，避免响应头注入
		const std::string name = baseName(utf8Name);
		std::string fallback;
		bool asciiOnly = true;
		for (unsigned char c : name)
		{
			const bool printableAscii = (c >= 0x20 && c < 0x7F);
			if (printableAscii && c != '"' && c != '\\')
			{
				fallback.push_back(static_cast<char>(c));
			}
			else
			{
				fallback.push_back('_');
			}
			if (!printableAscii || c == '"' || c == '\\')
			{
				asciiOnly = false;
			}
		}
		if (fallback.empty())
		{
			fallback = "download";
		}

		std::string header = "attachment; filename=\"" + fallback + "\"";
		if (!asciiOnly)
		{
			header += "; filename*=UTF-8''" + percentEncode(name);
		}
		return header;
	}

	/**
	 * 根据扩展名或数据库中保存的 MIME 推断 Content-Type
	 */
	inline std::string guessContentType(const std::string& fileName, const std::string& storedType)
	{
		// 数据库里已经是 MIME 就直接用
		if (storedType.find('/') != std::string::npos)
		{
			return storedType;
		}

		std::string ext;
		const std::string::size_type pos = fileName.find_last_of('.');
		if (pos != std::string::npos)
		{
			ext = fileName.substr(pos + 1);
			for (char& c : ext)
			{
				if (c >= 'A' && c <= 'Z')
				{
					c = static_cast<char>(c - 'A' + 'a');
				}
			}
		}

		if (ext == "jpg" || ext == "jpeg") return "image/jpeg";
		if (ext == "png")  return "image/png";
		if (ext == "gif")  return "image/gif";
		if (ext == "bmp")  return "image/bmp";
		if (ext == "webp") return "image/webp";
		if (ext == "svg")  return "image/svg+xml";
		if (ext == "pdf")  return "application/pdf";
		if (ext == "txt")  return "text/plain; charset=utf-8";
		if (ext == "csv")  return "text/csv; charset=utf-8";
		if (ext == "json") return "application/json; charset=utf-8";
		if (ext == "xml")  return "application/xml; charset=utf-8";
		if (ext == "html" || ext == "htm") return "text/html; charset=utf-8";
		if (ext == "doc")  return "application/msword";
		if (ext == "docx") return "application/vnd.openxmlformats-officedocument.wordprocessingml.document";
		if (ext == "xls")  return "application/vnd.ms-excel";
		if (ext == "xlsx") return "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
		if (ext == "ppt")  return "application/vnd.ms-powerpoint";
		if (ext == "pptx") return "application/vnd.openxmlformats-officedocument.presentationml.presentation";
		if (ext == "zip")  return "application/zip";
		if (ext == "rar")  return "application/vnd.rar";
		if (ext == "7z")   return "application/x-7z-compressed";
		if (ext == "mp4")  return "video/mp4";
		if (ext == "mp3")  return "audio/mpeg";
		if (ext == "wav")  return "audio/wav";

		return "application/octet-stream";
	}
}

#endif // !_HTTP_DOWNLOAD_HELPER_H_
