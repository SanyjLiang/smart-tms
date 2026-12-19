package com.zeroone.star.project.util;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import org.springframework.util.StringUtils;

import java.time.LocalDate;
import java.util.Collections;

/**
 * <p>
 * 描述：业务资料模块公共辅助工具（登录上下文安全读取、分页兜底、参数校验）
 * </p>
 *
 * @author j3
 * @since 2026-11-30
 */
public final class BusinessMaterialHelper {

    public static final Long DEFAULT_USER_ID = 1L;
    public static final String DEFAULT_USER_NAME = "admin";
    private static final int MAX_USER_NAME_LENGTH = 50;

    private BusinessMaterialHelper() {
    }

    /**
     * 安全获取当前登录用户（脱离网关/无请求上下文时不抛异常）
     */
    public static UserDTO getCurrentUserSafely(UserHolder userHolder) {
        if (userHolder == null) {
            return null;
        }
        try {
            return userHolder.getCurrentUser();
        } catch (Throwable ignored) {
            return null;
        }
    }

    /**
     * 解析创建人 ID，缺失或格式异常时回退默认值
     */
    public static Long resolveUserId(UserDTO user) {
        if (user == null || !StringUtils.hasText(user.getId())) {
            return DEFAULT_USER_ID;
        }
        try {
            long val = Long.parseLong(user.getId().trim());
            return val >= 0 ? val : DEFAULT_USER_ID;
        } catch (NumberFormatException ignored) {
            return DEFAULT_USER_ID;
        }
    }

    /**
     * 解析创建人名称，截断至数据库最大长度 50，缺失时回退默认值
     */
    public static String resolveUserName(UserDTO user) {
        if (user == null || !StringUtils.hasText(user.getUsername())) {
            return DEFAULT_USER_NAME;
        }
        String name = user.getUsername().trim();
        if (name.isEmpty()) {
            return DEFAULT_USER_NAME;
        }
        return name.length() > MAX_USER_NAME_LENGTH ? name.substring(0, MAX_USER_NAME_LENGTH) : name;
    }

    /**
     * 解析当前登录用户的企业 ID
     */
    public static Long resolveEnterpriseId(UserDTO user) {
        return user == null ? null : user.getEnterpriseId();
    }

    /**
     * 校验日期区间合法性
     */
    public static void validateDateRange(LocalDate begin, LocalDate end) {
        if (begin != null && end != null && begin.isAfter(end)) {
            throw new IllegalArgumentException("开始日期不能晚于结束日期");
        }
    }

    /**
     * 校验 0/1 状态标志合法性
     */
    public static void validateBinaryFlag(Integer flag, String fieldDesc) {
        if (flag != null && flag != 0 && flag != 1) {
            throw new IllegalArgumentException(fieldDesc + "仅支持0或1");
        }
    }

    /**
     * 确保分页结果中的 rows 不为 null（避免全局 non_null 序列化丢失 rows 字段）
     */
    public static <T> PageDTO<T> ensureRowsNotNull(PageDTO<T> pageDTO) {
        if (pageDTO != null && pageDTO.getRows() == null) {
            pageDTO.setRows(Collections.emptyList());
        }
        return pageDTO;
    }

    /**
     * 安全解析正整数 ID（用于关键字匹配数字主键，避免超长数字触发 NumberFormatException）
     */
    public static Long tryParsePositiveLong(String text) {
        if (!StringUtils.hasText(text)) {
            return null;
        }
        String trimmed = text.trim();
        if (trimmed.length() > 19) {
            return null;
        }
        for (int i = 0; i < trimmed.length(); i++) {
            if (!Character.isDigit(trimmed.charAt(i))) {
                return null;
            }
        }
        try {
            long val = Long.parseLong(trimmed);
            return val > 0 ? val : null;
        } catch (NumberFormatException ignored) {
            return null;
        }
    }
}
