package com.zeroone.star.login.service;

import com.zeroone.star.project.vo.login.CaptchaVO;

/**
 * 登录图形验证码服务接口。
 */
public interface ICaptchaService {

    /**
     * 生成登录用的四位数字验证码。
     * @return 验证码唯一标识、图片 Base64 和有效期
     */
    CaptchaVO generate();

    /**
     * 校验验证码答案。提交非空答案后，同一验证码不可再次使用。
     * @param uuid 验证码唯一标识
     * @param code 用户输入的四位数字
     * @return 答案正确且验证码有效时返回 true
     */
    boolean verifyAndConsume(String uuid, String code);

    /**
     * 预校验验证码。校验成功后签发一次性的登录校验标记，供随后登录使用。
     *
     * @param uuid 验证码唯一标识
     * @param code 用户输入的四位数字
     * @return 答案正确且验证码有效时返回 true
     */
    boolean verify(String uuid, String code);
}
