package com.zeroone.star.project.config.swagger;

import io.swagger.v3.oas.models.Components;
import io.swagger.v3.oas.models.OpenAPI;
import io.swagger.v3.oas.models.info.Contact;
import io.swagger.v3.oas.models.info.Info;
import io.swagger.v3.oas.models.info.License;
import io.swagger.v3.oas.models.security.SecurityRequirement;
import io.swagger.v3.oas.models.security.SecurityScheme;
import org.springdoc.core.customizers.GlobalOpenApiCustomizer;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.http.HttpHeaders;
import io.swagger.v3.oas.models.media.Content;
import io.swagger.v3.oas.models.media.MediaType;
import io.swagger.v3.oas.models.responses.ApiResponse;



/**
 * <p>
 * 描述：Swagger配置
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Configuration
public class SwaggerConfig {
    /**
     * 注入全局扩展参数
     * @return GlobalOpenApiCustomizer对象
     */
    @Bean
    public GlobalOpenApiCustomizer orderGlobalOpenApiCustomizer() {
        return openApi -> {
            // 全局添加鉴权参数；不注入随机扩展字段，保证在线文档和离线导出可重复。
            if (openApi.getPaths() != null) {
                openApi.getPaths().forEach((path, pathItem) ->
                        pathItem.readOperations().forEach(operation -> {
                            operation.addSecurityItem(new SecurityRequirement()
                                    .addList(HttpHeaders.AUTHORIZATION));

                            // 兼容 Knife4j：补充响应示例缺失的 summary
                            if (operation.getResponses() != null) {
                                operation.getResponses().values().forEach(response -> {
                                    if (response.getContent() != null) {
                                        response.getContent().values().forEach(mediaType -> {
                                            if (mediaType.getExamples() != null) {
                                                mediaType.getExamples().forEach((name, example) -> {
                                                    if (example != null &&
                                                            (example.getSummary() == null ||
                                                                    example.getSummary().isBlank())) {
                                                        example.setSummary(name);
                                                    }
                                                });
                                            }
                                        });
                                    }
                                });
                            }
                        }));
            }
        };
    }

    /**
     * 构建OpenAPI对象
     * @return OpenAPI对象
     */
    @Bean
    public OpenAPI customOpenApi() {
        return new OpenAPI()
                .info(createApiInfo())
                // 添加全局安全认证
                .addSecurityItem(new SecurityRequirement().addList(HttpHeaders.AUTHORIZATION))
                .components(new Components().addSecuritySchemes(HttpHeaders.AUTHORIZATION,
                        new SecurityScheme().name(HttpHeaders.AUTHORIZATION).type(SecurityScheme.Type.HTTP).scheme("bearer")));
    }

    /**
     * 构建文档说明对象
     * @return ApiInfo对象
     */
    private Info createApiInfo() {
        return new Info()
                .title("前后端API接口文档")
                .description("用于前后端交互，提供一套API说明")
                .version("1.0.0")
                .termsOfService("https://space.bilibili.com/1653229811/?spm_id_from=333.999.0.0")
                .contact(new Contact()
                        .name("零壹星球")
                        .url("https://space.bilibili.com/1653229811/?spm_id_from=333.999.0.0")
                        .email("01xq@mail.com"))
                .license(new License()
                        .name("Apache 2.0")
                        .url("https://www.apache.org/licenses/LICENSE-2.0.html"));
    }


    /**
     * 给所有接口补充统一的参数错误响应说明，解决文档“零错误响应”问题；
     */
    @Bean
    public GlobalOpenApiCustomizer globalErrorResponseCustomizer() {
        return openApi -> {
            if (openApi.getPaths() == null) {
                return;
            }
            openApi.getPaths().values().forEach(pathItem ->
                    pathItem.readOperations().forEach(operation -> {
                        if (operation.getResponses() == null) {
                            return;
                        }
                        // ① 修复 "*/*"：把默认媒体类型规范成 application/json
                        operation.getResponses().values().forEach(resp -> {
                            if (resp.getContent() != null && resp.getContent().containsKey("*/*")) {
                                resp.getContent().addMediaType("application/json",
                                        resp.getContent().remove("*/*"));
                            }
                        });
                        // ② 补充统一的 9995 参数错误响应说明
                        operation.getResponses().addApiResponse("9995", new ApiResponse()
                                .description("参数错误（实际 HTTP 200，body 中 code=9995）")
                                .content(new Content().addMediaType("application/json",
                                        new MediaType().example(
                                                "{\"code\":9995,\"message\":\"[field]参数不合法\",\"data\":null}"))));

                        // 补充完整错误码表
                        operation.getResponses().addApiResponse("401", new ApiResponse()
                                .description("暂未登录或TOKEN已经过期（网关返回）")
                                .content(new Content().addMediaType("application/json",
                                        new MediaType().example("{\"code\":401,\"message\":\"暂未登录或TOKEN已经过期\",\"data\":null}"))));
                        operation.getResponses().addApiResponse("403", new ApiResponse()
                                .description("没有相关权限")
                                .content(new Content().addMediaType("application/json",
                                        new MediaType().example("{\"code\":403,\"message\":\"没有相关权限\",\"data\":null}"))));
                        operation.getResponses().addApiResponse("9994", new ApiResponse()
                                .description("服务器错误")
                                .content(new Content().addMediaType("application/json",
                                        new MediaType().example("{\"code\":9994,\"message\":\"服务器错误\",\"data\":null}"))));
                        operation.getResponses().addApiResponse("9999", new ApiResponse()
                                .description("操作失败")
                                .content(new Content().addMediaType("application/json",
                                        new MediaType().example("{\"code\":9999,\"message\":\"操作失败\",\"data\":null}"))));

                    }));
        };
    }


}
