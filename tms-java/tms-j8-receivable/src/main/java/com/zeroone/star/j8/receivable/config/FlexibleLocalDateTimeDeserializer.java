package com.zeroone.star.j8.receivable.config;

import com.fasterxml.jackson.core.JsonParser;
import com.fasterxml.jackson.core.JsonToken;
import com.fasterxml.jackson.databind.DeserializationContext;
import com.fasterxml.jackson.databind.JsonDeserializer;
import com.fasterxml.jackson.databind.JsonMappingException;

import java.io.IOException;
import java.time.Instant;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.ZoneId;
import java.time.format.DateTimeFormatter;
import java.time.format.DateTimeParseException;

/**
 * <p>
 * 描述：宽容的 LocalDateTime 反序列化器，只在应收服务内生效
 * </p>
 * <p>默认的 Jackson LocalDateTime 只认 ISO 格式（yyyy-MM-ddTHH:mm:ss），
 * 而接口文档与前端习惯传「yyyy-MM-dd HH:mm:ss」，调试工具还常把未填字段传成空串。
 * 这里统一兼容：空串按未传处理（交给 @NotNull 报业务提示），
 * 同时接受 ISO、空格分隔的日期时间、纯日期与毫秒时间戳</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
public class FlexibleLocalDateTimeDeserializer extends JsonDeserializer<LocalDateTime> {

    private static final DateTimeFormatter DATE_TIME_SECONDS =
            DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");

    private static final DateTimeFormatter DATE_TIME_MINUTES =
            DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm");

    private static final DateTimeFormatter DATE_ONLY =
            DateTimeFormatter.ofPattern("yyyy-MM-dd");

    @Override
    public LocalDateTime deserialize(JsonParser parser, DeserializationContext context) throws IOException {
        if (parser.hasToken(JsonToken.VALUE_NUMBER_INT)) {
            return LocalDateTime.ofInstant(Instant.ofEpochMilli(parser.getLongValue()), ZoneId.systemDefault());
        }
        String text = parser.getValueAsString();
        if (text == null || text.isBlank()) {
            return null;
        }
        // 统一成空格分隔，并截掉毫秒与时区尾巴，只保留到秒
        String value = text.trim().replace('T', ' ');
        if (value.length() > 19) {
            value = value.substring(0, 19);
        }
        LocalDateTime result = parse(value, DATE_TIME_SECONDS);
        if (result == null) {
            result = parse(value, DATE_TIME_MINUTES);
        }
        if (result == null) {
            try {
                result = LocalDate.parse(value, DATE_ONLY).atStartOfDay();
            } catch (DateTimeParseException ignored) {
                // 落到下面统一抛出可读错误
            }
        }
        if (result == null) {
            throw JsonMappingException.from(parser,
                    "日期格式不正确，应为 yyyy-MM-dd HH:mm:ss，实际值：" + text);
        }
        return result;
    }

    /**
     * 按指定格式解析，不匹配时返回 null 交给下一个格式尝试
     */
    private LocalDateTime parse(String value, DateTimeFormatter formatter) {
        try {
            return LocalDateTime.parse(value, formatter);
        } catch (DateTimeParseException ignored) {
            return null;
        }
    }
}
