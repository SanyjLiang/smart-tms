package com.zeroone.star.project.support.j9.waybill;

import com.fasterxml.jackson.core.JsonParser;
import com.fasterxml.jackson.core.JsonToken;
import com.fasterxml.jackson.databind.DeserializationContext;
import com.fasterxml.jackson.databind.JsonDeserializer;

import java.io.IOException;

/**
 * <p>
 * 运单操作整数类型转换，拒绝小数截断和超出范围的输入
 * </p>
 *
 * @since 2026-11-23
 */
public class StrictIntegerDeserializer extends JsonDeserializer<Integer> {

    @Override
    public Integer deserialize(JsonParser parser, DeserializationContext context) throws IOException {
        if (parser.hasToken(JsonToken.VALUE_NUMBER_INT)) {
            return parser.getIntValue();
        }
        if (parser.hasToken(JsonToken.VALUE_STRING)) {
            String value = parser.getText().trim();
            try {
                return Integer.valueOf(value);
            } catch (NumberFormatException exception) {
                throw context.weirdStringException(value, Integer.class, "必须为Integer范围内的整数");
            }
        }
        return (Integer) context.handleUnexpectedToken(Integer.class, parser);
    }
}
