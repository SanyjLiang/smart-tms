package com.zeroone.star.bizoffice.service.log;

import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j4.bizoffice.log.OperatorLogAddDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import jakarta.servlet.http.HttpServletRequest;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Component;
import org.springframework.util.StringUtils;
import org.springframework.web.context.request.RequestAttributes;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

/**
 * <p>
 * 描述：操作日志记录器，组装请求上下文并远程调用系统日志服务，任何异常均不影响主业务
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
@Slf4j
@Component
@RequiredArgsConstructor
public class OperationLogRecorder {

    /**
     * 请求成功标识
     */
    private static final int SUCCESS_FLAG = 1;

    /**
     * 请求失败标识
     */
    private static final int FAIL_FLAG = 0;

    /**
     * 操作模块最大长度（与新增操作日志DTO校验一致）
     */
    private static final int MAX_MODULE_LENGTH = 50;

    /**
     * 操作人名称最大长度（与新增操作日志DTO校验一致）
     */
    private static final int MAX_USER_NAME_LENGTH = 50;

    /**
     * 请求路径最大长度（与新增操作日志DTO校验一致）
     */
    private static final int MAX_URL_LENGTH = 100;

    /**
     * 失败原因最大长度
     */
    private static final int MAX_FAIL_REASON_LENGTH = 500;

    /**
     * 无登录用户时的默认操作人
     */
    private static final String DEFAULT_USER_NAME = "system";

    private final SyslogOperationLogClient syslogOperationLogClient;
    private final UserHolder userHolder;
    private final EnterpriseAccessService enterpriseAccessService;

    /**
     * 记录操作成功日志
     * @param module  操作模块
     * @param content 操作内容，可为空
     */
    public void recordSuccess(String module, String content) {
        record(module, content, SUCCESS_FLAG, null);
    }

    /**
     * 记录操作失败日志
     * @param module     操作模块
     * @param content    操作内容，可为空
     * @param failReason 失败原因
     */
    public void recordFail(String module, String content, String failReason) {
        record(module, content, FAIL_FLAG, failReason);
    }

    /**
     * 记录操作日志，失败只打日志不影响主业务
     * @param module      操作模块
     * @param content     操作内容，可为空
     * @param successFlag 请求结果 1成功 0失败
     * @param failReason  失败原因，成功时为空
     */
    public void record(String module, String content, int successFlag, String failReason) {
        try {
            HttpServletRequest request = currentRequest();
            if (request == null) {
                // 没有请求上下文（如定时任务、异步线程）时无法提供必填的请求路径，直接跳过
                log.warn("无请求上下文，跳过操作日志记录，module={}", module);
                return;
            }
            OperatorLogAddDTO addDTO = new OperatorLogAddDTO();
            addDTO.setModule(truncate(module, MAX_MODULE_LENGTH));
            addDTO.setUrl(truncate(request.getRequestURI(), MAX_URL_LENGTH));
            addDTO.setMethod(request.getMethod());
            addDTO.setSuccessFlag(successFlag);
            addDTO.setContent(StringUtils.hasText(content) ? content : null);
            addDTO.setFailReason(successFlag == SUCCESS_FLAG ? null : truncate(failReason, MAX_FAIL_REASON_LENGTH));
            fillOperator(addDTO);

            JsonVO<Long> result = syslogOperationLogClient.addOperatorLog(addDTO);
            if (result == null || result.getCode() == null || result.getCode() != ResultStatus.SUCCESS.getCode()) {
                log.warn("写入操作日志失败，module={}，message={}", module, result == null ? null : result.getMessage());
            }
        } catch (Exception e) {
            log.error("写入操作日志异常，module={}", module, e);
        }
    }

    /**
     * 填充操作人与企业信息，取不到时使用默认值
     * @param addDTO 操作日志数据对象
     */
    private void fillOperator(OperatorLogAddDTO addDTO) {
        addDTO.setOperateUserId(0L);
        addDTO.setOperateUserName(DEFAULT_USER_NAME);
        Long enterpriseId = null;

        UserDTO currentUser = currentUser();
        if (currentUser != null) {
            if (StringUtils.hasText(currentUser.getId())) {
                try {
                    addDTO.setOperateUserId(Long.parseLong(currentUser.getId()));
                } catch (NumberFormatException e) {
                    log.warn("当前用户ID不是合法数字：{}", currentUser.getId());
                }
            }
            if (StringUtils.hasText(currentUser.getUsername())) {
                addDTO.setOperateUserName(truncate(currentUser.getUsername(), MAX_USER_NAME_LENGTH));
            }
            enterpriseId = currentUser.getEnterpriseId();
        }
        if (enterpriseId == null) {
            enterpriseId = resolveEnterpriseId();
        }
        addDTO.setEnterpriseId(enterpriseId);
    }

    /**
     * 获取当前登录用户，解析失败时返回null
     * @return 当前登录用户
     */
    private UserDTO currentUser() {
        try {
            return userHolder.getCurrentUser();
        } catch (Exception e) {
            log.warn("获取当前登录用户失败：{}", e.getMessage());
            return null;
        }
    }

    /**
     * 从业务侧解析当前企业，失败时按0处理
     * @return 当前企业ID
     */
    private Long resolveEnterpriseId() {
        try {
            Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();
            return enterpriseId == null ? 0L : enterpriseId;
        } catch (Exception e) {
            log.warn("获取当前企业失败，操作日志企业ID记为0：{}", e.getMessage());
            return 0L;
        }
    }

    /**
     * 获取当前请求对象
     * @return 当前请求，非Web线程时返回null
     */
    private HttpServletRequest currentRequest() {
        RequestAttributes attributes = RequestContextHolder.getRequestAttributes();
        if (attributes instanceof ServletRequestAttributes servletAttributes) {
            return servletAttributes.getRequest();
        }
        return null;
    }

    /**
     * 按最大长度截断字符串，避免超出日志服务的字段校验
     * @param value     原字符串
     * @param maxLength 最大长度
     * @return 截断后的字符串
     */
    private String truncate(String value, int maxLength) {
        if (value == null || value.length() <= maxLength) {
            return value;
        }
        return value.substring(0, maxLength);
    }
}
