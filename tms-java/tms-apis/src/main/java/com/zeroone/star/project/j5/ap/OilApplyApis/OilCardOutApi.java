package com.zeroone.star.project.j5.ap.OilApplyApis;

import com.zeroone.star.project.dto.j5.shipper.ggk.oilcardoutDTO;
import com.zeroone.star.project.vo.JsonVO;

public interface OilCardOutApi {
    JsonVO<String>oilcardoutapi(oilcardoutDTO oilcard);
}
