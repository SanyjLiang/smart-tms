package com.zeroone.star.project.support.j9.waybill;

import com.fasterxml.jackson.core.JsonParser;
import com.fasterxml.jackson.core.JsonToken;
import com.fasterxml.jackson.databind.DeserializationContext;
import com.fasterxml.jackson.databind.JsonDeserializer;

import java.io.IOException;

/**
 * <p>
 * 运单操作长整数转换，拒绝小数截断和超出范围的输入
 * </p>
 *
 * @since 2026-11-23
 */
public class StrictLongDeserializer extends JsonDeserializer<Long> {

    @Override
    public Long deserialize(JsonParser parser, DeserializationContext context) throws IOException {
        if (parser.hasToken(JsonToken.VALUE_NUMBER_INT)) {
            return parser.getLongValue();
        }
        if (parser.hasToken(JsonToken.VALUE_STRING)) {
            String value = parser.getText().trim();
            try {
                return Long.valueOf(value);
            } catch (NumberFormatException exception) {
                throw context.weirdStringException(value, Long.class, "必须为Long范围内的整数");
            }
        }
        return (Long) context.handleUnexpectedToken(Long.class, parser);
    }
}
