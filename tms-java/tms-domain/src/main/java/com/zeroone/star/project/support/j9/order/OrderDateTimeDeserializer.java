package com.zeroone.star.project.support.j9.order;

import com.fasterxml.jackson.core.JsonParser;
import com.fasterxml.jackson.databind.DeserializationContext;
import com.fasterxml.jackson.databind.JsonDeserializer;
import java.io.IOException;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.time.format.DateTimeParseException;

/**
 * 订单时间解析器，支持前端空格格式及ISO本地时间格式。
 *
 * @author j9
 */
public class OrderDateTimeDeserializer extends JsonDeserializer<LocalDateTime> {

    /**
     * 解析无时区的订单业务时间。
     *
     * @param parser JSON解析器
     * @param context 反序列化上下文
     * @return 解析后的本地时间
     * @throws IOException 请求内容无法读取或时间格式不合法
     */
    @Override
    public LocalDateTime deserialize(JsonParser parser, DeserializationContext context) throws IOException {
        if (!parser.hasToken(com.fasterxml.jackson.core.JsonToken.VALUE_STRING)) {
            return (LocalDateTime) context.handleUnexpectedToken(LocalDateTime.class, parser);
        }
        String value = parser.getText().trim();
        try {
            return LocalDateTime.parse(value.replace(' ', 'T'), DateTimeFormatter.ISO_LOCAL_DATE_TIME);
        } catch (DateTimeParseException exception) {
            return (LocalDateTime) context.handleWeirdStringValue(LocalDateTime.class, value,
                    "时间格式应为yyyy-MM-dd HH:mm:ss或ISO本地时间格式");
        }
    }
}
