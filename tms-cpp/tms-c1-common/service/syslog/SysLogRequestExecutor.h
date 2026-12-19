#ifndef _SYS_LOG_REQUEST_EXECUTOR_H_
#define _SYS_LOG_REQUEST_EXECUTOR_H_

#include "oatpp/web/client/HttpRequestExecutor.hpp"

#include <string>

namespace syslog
{
	/**
	 * HttpRequestExecutor with a fixed URL context path.
	 *
	 * oatpp 1.3.0 has no base-path notion in ApiClient: the executor only knows
	 * host/port. The syslog service lives under "/syslog", so every request
	 * path gets that prefix here. The address itself comes from SysLogConfig.h.
	 *
	 * Note: oatpp's outgoing::Request::send() writes " /" before the path, so
	 * the path passed to the base executor must NOT start with '/', otherwise
	 * the wire request becomes "//syslog/..." (the Java side answers 500).
	 */
	class SysLogRequestExecutor : public oatpp::web::client::HttpRequestExecutor
	{
	private:
		std::string m_contextPath;
	public:
		SysLogRequestExecutor(const std::shared_ptr<oatpp::network::ClientConnectionProvider>& connectionProvider,
			const std::string& contextPath)
			: oatpp::web::client::HttpRequestExecutor(connectionProvider)
			, m_contextPath(contextPath)
		{}

	protected:
		std::shared_ptr<Response> executeOnce(const String& method,
			const String& path,
			const Headers& headers,
			const std::shared_ptr<Body>& body,
			const std::shared_ptr<ConnectionHandle>& connectionHandle) override
		{
			return HttpRequestExecutor::executeOnce(method, oatpp::String(joinPath(path)),
				headers, body, connectionHandle);
		}

		oatpp::async::CoroutineStarterForResult<const std::shared_ptr<Response>&>
		executeOnceAsync(const String& method,
			const String& path,
			const Headers& headers,
			const std::shared_ptr<Body>& body,
			const std::shared_ptr<ConnectionHandle>& connectionHandle) override
		{
			return HttpRequestExecutor::executeOnceAsync(method, oatpp::String(joinPath(path)),
				headers, body, connectionHandle);
		}

	private:
		std::string joinPath(const String& path) const
		{
			std::string fullPath = m_contextPath + std::string(path->c_str());
			if (!fullPath.empty() && fullPath[0] == '/') fullPath = fullPath.substr(1);
			return fullPath;
		}
	};
}

#endif // !_SYS_LOG_REQUEST_EXECUTOR_H_
