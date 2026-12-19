package com.zeroone.star.login.service;

import com.zeroone.star.login.fallback.OauthServiceFallbackFactory;
import org.springframework.cloud.openfeign.FeignClient;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.util.MultiValueMap;

import java.util.Map;

/**
 * <p>
 * 描述：授权声明式服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@FeignClient(value = "${sn.auth}", fallbackFactory = OauthServiceFallbackFactory.class)
public interface OauthService {
    /**
     * 记录错误信息的key
     */
    String ERROR_KEY = "error";

    /**
     * 获取认证令牌
     * @param parameters 参数列表
     * @return 结果数据
     */
    @PostMapping(value = "/oauth2/token", consumes = MediaType.APPLICATION_FORM_URLENCODED_VALUE,
            produces = MediaType.APPLICATION_JSON_VALUE)
    Map<String, Object> postAccessToken(@RequestBody MultiValueMap<String, String> parameters);

    /**
     * 撤销认证令牌
     * @param parameters 参数列表
     * @return 结果数据
     */
    @PostMapping(value = "/oauth2/revoke", consumes = MediaType.APPLICATION_FORM_URLENCODED_VALUE,
            produces = MediaType.APPLICATION_JSON_VALUE)
    Map<String, Object> revokeToken(@RequestBody MultiValueMap<String, String> parameters);

    /**
     * 重新加载指定用户的权限缓存
     * @param userId 用户编号
     * @return 刷新后的权限列表JSON串，降级时返回null
     */
    @PutMapping(value = "/open/resources/cache/perms")
    String reloadUserPermsCache(@RequestParam("userId") Long userId);
}
