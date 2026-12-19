package com.zeroone.star.employee.config;

import com.fasterxml.jackson.core.JsonParser;
import com.fasterxml.jackson.core.JsonToken;
import com.fasterxml.jackson.databind.DeserializationContext;
import com.fasterxml.jackson.databind.JsonDeserializer;
import com.fasterxml.jackson.databind.module.SimpleModule;
import org.springframework.boot.autoconfigure.jackson.Jackson2ObjectMapperBuilderCustomizer;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;

import java.io.IOException;

/**
 * <p>
 * 描述：员工服务 JSON 反序列化配置。
 * </p>
 * <p>
 * 员工 ID 是雪花算法生成的 19 位 Long，超过 JavaScript Number 的安全整数范围。
 * 接口响应中 employeeId 已经序列化为字符串；为了让前端把字符串原样回传，
 * 这里让 Jackson 同时接受数字和字符串形式的 Long，覆盖员工详情/修改的
 * employeeId，以及批量调部门表单里的 employeeIdList 等 Long 字段。
 * 批量删除接口已直接改用 {@code List<String>}，不依赖本配置。
 * </p>
 *
 * @author zeroone
 * @version 1.0.0
 */
@Configuration
public class JacksonConfig {

    /**
     * 注册兼容字符串的 Long 反序列化器。
     *
     * @return Jackson 构建器定制器
     */
    @Bean
    public Jackson2ObjectMapperBuilderCustomizer longStringDeserializerCustomizer() {
        SimpleModule module = new SimpleModule("LongStringModule");
        module.addDeserializer(Long.class, new LongStringDeserializer());
        return builder -> builder.modulesToInstall(module);
    }

    /**
     * 同时接受 JSON number 与 JSON string 的 Long 反序列化器。
     */
    private static class LongStringDeserializer extends JsonDeserializer<Long> {

        @Override
        public Long deserialize(JsonParser parser, DeserializationContext context) throws IOException {
            JsonToken token = parser.currentToken();
            if (token == JsonToken.VALUE_NULL) {
                return null;
            }
            if (token == JsonToken.VALUE_NUMBER_INT) {
                return parser.getLongValue();
            }
            if (token == JsonToken.VALUE_STRING) {
                String text = parser.getText().trim();
                if (text.isEmpty()) {
                    return null;
                }
                try {
                    return Long.valueOf(text);
                } catch (NumberFormatException e) {
                    return (Long) context.handleWeirdStringValue(Long.class, text, "无法转换为 Long");
                }
            }
            return (Long) context.handleUnexpectedToken(Long.class, parser);
        }
    }
}
