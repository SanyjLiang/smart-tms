package com.zeroone.star.project.config.swagger;

import io.swagger.v3.core.converter.ModelConverters;
import io.swagger.v3.oas.models.Components;
import io.swagger.v3.oas.models.OpenAPI;
import io.swagger.v3.oas.models.examples.Example;
import io.swagger.v3.oas.models.media.Schema;
import org.springdoc.core.customizers.GlobalOpenApiCustomizer;
import org.springframework.beans.factory.config.BeanDefinition;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.ClassPathScanningCandidateComponentProvider;
import org.springframework.context.annotation.Configuration;
import org.springframework.core.type.filter.AnnotationTypeFilter;
import org.springframework.util.ClassUtils;

import java.util.LinkedHashMap;
import java.util.Map;
import java.util.Set;

/**
 * <p>
 * 描述：把 j3 业务资料所有 VO 注册为 OpenAPI 数据模型。
 * 由于 Controller 的 @ApiResponse 只写 examples 不写 schema，springdoc 不会自动
 * 登记返回类型 VO，导致数据模型里只有请求 DTO。这里扫描 vo.j3 包下所有 VO，
 * 用 ModelConverters 生成 schema 补登记，让导出的 OpenAPI 包含全部数据模型。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @since 2026-11-23
 */
@Configuration
public class J3ModelRegistrationConfig {

    /** VO 所在包 */
    private static final String VO_BASE_PACKAGE = "com.zeroone.star.project.vo.j3";

    /**
     * 全局定制：注册所有 VO 模型。
     *
     * @return GlobalOpenApiCustomizer 对象
     */
    @Bean
    public GlobalOpenApiCustomizer j3ModelRegistrationCustomizer() {
        return openApi -> {
            Components components = openApi.getComponents();
            if (components == null) {
                return;
            }
            Map<String, Schema> schemas = components.getSchemas();
            if (schemas == null) {
                schemas = new LinkedHashMap<>();
                components.setSchemas(schemas);
            }
            registerVoModels(schemas);
            // 为所有数据模型指定 Apifox 导入目录
            schemas.values().forEach(schema -> schema.addExtension("x-apifox-folder", "j3"));
        };
    }

    /**
     * 全局定制：把响应里的具名示例 examples 转成单个 example。
     * knife4j 4.5.0 前端渲染不了响应的 examples，会导致接口详情页整页空白。
     *
     * @return GlobalOpenApiCustomizer 对象
     */
    @Bean
    public GlobalOpenApiCustomizer j3ResponseExampleCustomizer() {
        return openApi -> {
            if (openApi.getPaths() == null) {
                return;
            }
            openApi.getPaths().values().forEach(pathItem -> pathItem.readOperations().forEach(operation -> {
                if (operation.getResponses() == null) {
                    return;
                }
                operation.getResponses().values().forEach(response -> {
                    if (response.getContent() == null) {
                        return;
                    }
                    response.getContent().values().forEach(mediaType -> {
                        Map<String, Example> examples = mediaType.getExamples();
                        if (examples == null || examples.isEmpty()) {
                            return;
                        }
                        mediaType.setExample(examples.values().iterator().next().getValue());
                        mediaType.setExamples(null);
                    });
                });
            }));
        };
    }

    /**
     * 扫描 VO 包下所有带 @Schema 的类，用 ModelConverters 生成 schema 并登记。
     */
    private void registerVoModels(Map<String, Schema> schemas) {
        ClassPathScanningCandidateComponentProvider scanner =
                new ClassPathScanningCandidateComponentProvider(false);
        scanner.addIncludeFilter(new AnnotationTypeFilter(io.swagger.v3.oas.annotations.media.Schema.class));

        Set<BeanDefinition> candidates = scanner.findCandidateComponents(VO_BASE_PACKAGE);
        for (BeanDefinition beanDef : candidates) {
            String className = beanDef.getBeanClassName();
            if (className == null) {
                continue;
            }
            try {
                Class<?> voClass = ClassUtils.forName(className, getClass().getClassLoader());
                Map<String, Schema> resolved = ModelConverters.getInstance().readAll(voClass);
                resolved.forEach(schemas::putIfAbsent);
            } catch (Exception e) {
                System.err.println("[J3ModelRegistrationConfig] 跳过 VO 模型注册: " + className + " - " + e.getMessage());
            }
        }
    }
}
