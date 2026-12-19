package com.zeroone.star.project.j2.l;

import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.j2.CertificateExpireVO;
import com.zeroone.star.project.vo.login.j2.IndexOverviewVO;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>描述：首页（数字概览、证件过期分析）接口定义</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Tag(name = "首页")
public interface IndexApis {

    /** 数字概览：司机、车辆、订单、运单数量 */
    JsonVO<IndexOverviewVO> queryOverview();

    /** 证件过期分析：已到期、3/7/15/30天内到期、未到期 */
    JsonVO<CertificateExpireVO> queryCertificateExpire();
}
