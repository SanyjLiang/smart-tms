package com.zeroone.star.login.service.impl;

import cn.hutool.core.img.ImgUtil;
import com.jhlabs.image.RippleFilter;
import com.jhlabs.image.TransformFilter;
import com.jhlabs.image.WaterFilter;
import com.pig4cloud.captcha.SpecCaptcha;
import com.pig4cloud.captcha.base.Captcha;
import com.zeroone.star.login.service.ICaptchaService;
import com.zeroone.star.project.constant.RedisConstant;
import com.zeroone.star.project.vo.login.CaptchaVO;
import lombok.RequiredArgsConstructor;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.stereotype.Service;

import java.awt.AlphaComposite;
import java.awt.BasicStroke;
import java.awt.Font;
import java.awt.Graphics2D;
import java.awt.RenderingHints;
import java.awt.image.BufferedImage;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.time.Duration;
import java.util.UUID;

/**
 * 登录图形验证码服务实现类。
 */
@Service
@RequiredArgsConstructor
public class CaptchaServiceImpl implements ICaptchaService {

    private static final String KEY_PREFIX = "tms:login:captcha:";
    private static final int CODE_LENGTH = 4;
    private static final int EXPIRE_SECONDS = 120;
    private static final Font IMAGE_FONT = new Font(Font.SANS_SERIF, Font.ITALIC, 35);

    private final StringRedisTemplate redis;

    /**
     * 生成图形验证码。
     * @return 包含验证码图片 Base64 数据地址和有效期的 VO
     */
    @Override
    public CaptchaVO generate() {
        String uuid = UUID.randomUUID().toString();
        SpecCaptcha captcha = new SpecCaptcha(125, 45, CODE_LENGTH, IMAGE_FONT);
        captcha.setCharType(Captcha.TYPE_ONLY_NUMBER);
        String answer = captcha.text();
        String imageBase64 = renderImage(captcha);

        redis.opsForValue().set(KEY_PREFIX + uuid, answer, Duration.ofSeconds(EXPIRE_SECONDS));

        CaptchaVO vo = new CaptchaVO();
        vo.setUuid(uuid);
        vo.setImageBase64(imageBase64);
        vo.setExpireSeconds(EXPIRE_SECONDS);
        return vo;
    }

    /**
     * 给插件生成的图片叠加水波纹和半透明细干扰线。
     * @param captcha 已完成数字和字体设置的验证码实例
     * @return 用于前端显示的 PNG Base64 数据地址
     */
    private static String renderImage(SpecCaptcha captcha) {
        ByteArrayOutputStream png = new ByteArrayOutputStream();
        if (!captcha.out(png)) {
            throw new IllegalStateException("验证码图片生成失败");
        }
        BufferedImage original = ImgUtil.read(new ByteArrayInputStream(png.toByteArray()));

        WaterFilter water = new WaterFilter();
        water.setEdgeAction(TransformFilter.CLAMP);
        water.setAmplitude(1.55f);
        water.setPhase(10f);
        water.setWavelength(2f);

        RippleFilter ripple = new RippleFilter();
        ripple.setEdgeAction(TransformFilter.CLAMP);
        ripple.setXAmplitude(3.3f);
        ripple.setYAmplitude(2.2f);
        ripple.setXWavelength(13f);
        ripple.setYWavelength(5f);

        BufferedImage distorted = ripple.filter(water.filter(original, null), null);
        Graphics2D graphics = distorted.createGraphics();
        try {
            graphics.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
            graphics.setStroke(new BasicStroke(0.85f));
            graphics.setComposite(AlphaComposite.SrcOver.derive(0.62f));
            captcha.drawLine(3, graphics);
        } finally {
            graphics.dispose();
        }
        return ImgUtil.toBase64DataUri(distorted, "png");
    }

    @Override
    public boolean verifyAndConsume(String uuid, String code) {
        if (uuid == null || uuid.isBlank() || code == null || code.isBlank()) {
            return false;
        }

        String input = code.trim();
        String verifiedAnswer = redis.opsForValue().getAndDelete(RedisConstant.LOGIN_CAPTCHA_VERIFIED_PREFIX + uuid);
        if (input.equals(verifiedAnswer)) {
            return true;
        }

        // 原子读取并删除，同一个验证码只能用来提交一次。
        String answer = redis.opsForValue().getAndDelete(KEY_PREFIX + uuid);
        return input.length() == CODE_LENGTH && input.equals(answer);
    }

    @Override
    public boolean verify(String uuid, String code) {
        if (uuid == null || uuid.isBlank() || code == null || code.isBlank()) {
            return false;
        }

        String input = code.trim();
        String answer = redis.opsForValue().getAndDelete(KEY_PREFIX + uuid);
        boolean valid = input.length() == CODE_LENGTH && input.equals(answer);
        if (valid) {
            redis.opsForValue().set(RedisConstant.LOGIN_CAPTCHA_VERIFIED_PREFIX + uuid, input,
                    Duration.ofSeconds(EXPIRE_SECONDS));
        }
        return valid;
    }
}
