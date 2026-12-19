#include "stdafx.h"
#include "FeedbackService.h"
#include "../../dao/my_dao/feedback_dao.h"
#include <atomic>
#include <chrono>
#include <ctime>
#include <string>

namespace
{
	//取当前时间字符串，格式 yyyy-MM-dd HH:mm:ss
	std::string nowString()
	{
		const std::time_t now = std::time(nullptr);
		std::tm tmValue{};
#ifdef _WIN32
		localtime_s(&tmValue, &now);
#else
		localtime_r(&now, &tmValue);
#endif
		char buffer[32] = { 0 };
		std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tmValue);
		return std::string(buffer);
	}

	//生成主键：毫秒时间戳左移20位 + 自增序号，t_feedback.feedback_id 不是自增列
	uint64_t nextId()
	{
		static std::atomic<uint64_t> sequence{ 0 };
		const uint64_t timestamp = static_cast<uint64_t>(
			std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::system_clock::now().time_since_epoch()).count());
		const uint64_t suffix = sequence.fetch_add(1) & 0xFFFFF;
		return (timestamp << 20) | suffix;
	}

	//把图片URL列表序列化成JSON数组字符串，存进 feedback_attachment
	std::string serializeImageUrls(const oatpp::List<oatpp::String>& imageUrlList)
	{
		if (!imageUrlList || imageUrlList->empty()) return "";
		std::string result = "[";
		bool first = true;
		for (const auto& item : *imageUrlList)
		{
			const std::string url = item ? item.getValue("") : "";
			if (!first) result += ",";
			first = false;
			result += "\"";
			for (const char ch : url)
			{
				if (ch == '"' || ch == '\\') result += '\\';
				result += ch;
			}
			result += "\"";
		}
		result += "]";
		return result;
	}

	//从令牌载荷里取用户ID，取不到按 0 处理，避免因为令牌信息不全导致接口失败
	uint64_t parseUserId(const std::string& userId)
	{
		if (userId.empty()) return 0;
		try
		{
			std::size_t parsed = 0;
			const uint64_t value = std::stoull(userId, &parsed);
			return parsed == userId.size() ? value : 0;
		}
		catch (...)
		{
			return 0;
		}
	}
}

std::string FeedbackService::submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
{
	if (!dto)
	{
		throw std::invalid_argument("request body is required");
	}

	const std::string error = dto->validate();
	if (!error.empty())
	{
		throw std::invalid_argument(error);
	}

	FeedbackDO data;
	data.setFeedbackId(nextId());
	data.setFeedbackContent(dto->content.getValue(""));

	const std::string imageUrls = serializeImageUrls(dto->imageUrlList);
	if (!imageUrls.empty())
	{
		data.setFeedbackAttachment(imageUrls);
	}

	//当前 c1-common 的令牌载荷只带用户ID和用户名，部门与用户类型暂用默认值
	data.setCreateUserId(parseUserId(payload.getId()));
	data.setCreateUserName(payload.getUsername().empty() ? "unknown" : payload.getUsername());
	data.setDepartmentId(0);
	data.setCreateUserType(1);
	data.setCreateUserTypeDesc("user");

	const std::string now = nowString();
	data.setCreateTime(now);
	data.setUpdateTime(now);

	FeedbackDAO dao;
	if (dao.insertFeedback(data) != 1)
	{
		throw std::runtime_error("feedback insert failed");
	}
	return std::to_string(data.getFeedbackId());
}
