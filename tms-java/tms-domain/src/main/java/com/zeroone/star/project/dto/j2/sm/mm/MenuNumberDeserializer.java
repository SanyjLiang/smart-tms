package com.zeroone.star.project.dto.j2.sm.mm;

import com.fasterxml.jackson.core.JsonParser;
import com.fasterxml.jackson.core.JsonToken;
import com.fasterxml.jackson.databind.DeserializationContext;
import com.fasterxml.jackson.databind.JsonDeserializer;

import java.io.IOException;

/** 菜单数值参数禁止小数截断；兼容前端以十进制字符串传递长整数ID。 */
public final class MenuNumberDeserializer {
    private MenuNumberDeserializer() {
    }

    private static String integerText(JsonParser parser, DeserializationContext context,
                                      Class<?> target) throws IOException {
        if (parser.hasToken(JsonToken.VALUE_NUMBER_INT)) {
            return parser.getText();
        }
        if (parser.hasToken(JsonToken.VALUE_STRING) && parser.getText().matches("[+-]?\\d+")) {
            return parser.getText();
        }
        return context.reportInputMismatch(target, "必须传入整数或十进制整数字符串");
    }

    public static class IntegerValue extends JsonDeserializer<Integer> {
        @Override
        public Integer deserialize(JsonParser parser, DeserializationContext context) throws IOException {
            String text = integerText(parser, context, Integer.class);
            try {
                return Integer.valueOf(text);
            } catch (NumberFormatException e) {
                return (Integer) context.handleWeirdStringValue(Integer.class, text, "整数超出允许范围");
            }
        }
    }

    public static class LongValue extends JsonDeserializer<Long> {
        @Override
        public Long deserialize(JsonParser parser, DeserializationContext context) throws IOException {
            String text = integerText(parser, context, Long.class);
            try {
                return Long.valueOf(text);
            } catch (NumberFormatException e) {
                return (Long) context.handleWeirdStringValue(Long.class, text, "ID超出允许范围");
            }
        }
    }
}
