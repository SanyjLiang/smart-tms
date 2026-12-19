package com.zeroone.star.j8.receivable.config;

import org.springframework.boot.autoconfigure.jackson.Jackson2ObjectMapperBuilderCustomizer;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：应收服务的 Jackson 配置
 * </p>
 * <p>只在本服务的 ObjectMapper 上把 LocalDateTime 的反序列化换成宽容实现，
 * 让 yyyy-MM-dd HH:mm:ss 与空串都能被正确处理，不修改公共模块的全局配置</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@Configuration
public class JacksonInit {

    /**
     * 用 builder 定制器而不是 SimpleModule，保证覆盖顺序确定：
     * 定制器里的反序列化器在自动配置的内置模块之后注册，不会被 java.time 默认实现盖回去
     */
    @Bean
    public Jackson2ObjectMapperBuilderCustomizer flexibleLocalDateTimeCustomizer() {
        return builder -> builder.deserializerByType(LocalDateTime.class,
                new FlexibleLocalDateTimeDeserializer());
    }
}
